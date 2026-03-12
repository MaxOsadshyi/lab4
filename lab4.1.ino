#include <Arduino.h>
#include <stack>

template<typename T>
struct Node {
  T data;
  Node *left, *right;
};

template<typename T>
Node<T>* createNode(T item) {
  Node<T>* temp = (Node<T>*)malloc(sizeof(Node<T>));
  if (temp) {
    temp->data = item;
    temp->left = temp->right = NULL;
  }
  return temp;
}

// ІТЕРАТИВНА вставка
template<typename T>
void insertIterative(Node<T>* &root, T data) {
  Node<T>* newNode = createNode<T>(data);

  if (!root) {
    root = newNode;
    return;
  }

  Node<T>* curr = root;
  Node<T>* parent = NULL;

  while (curr) {
    parent = curr;

    if (data < curr->data)
      curr = curr->left;
    else
      curr = curr->right;
  }

  if (data < parent->data)
    parent->left = newNode;
  else
    parent->right = newNode;
}

// Видалення дерева
template<typename T>
void deleteTreeIterative(Node<T>* root) {

  if (!root) return;

  std::stack<Node<T>*> s;
  s.push(root);

  while (!s.empty()) {

    Node<T>* curr = s.top();
    s.pop();

    if (curr->left)  s.push(curr->left);
    if (curr->right) s.push(curr->right);

    free(curr);
  }
}

// QuickSort
template<typename T>
void quickSort(T arr[], int left, int right) {

  int i = left;
  int j = right;

  T pivot = arr[(left + right) / 2];

  while (i <= j) {

    while (arr[i] < pivot) i++;
    while (arr[j] > pivot) j--;

    if (i <= j) {
      T tmp = arr[i];
      arr[i] = arr[j];
      arr[j] = tmp;
      i++;
      j--;
    }
  }

  if (left < j) quickSort(arr, left, j);
  if (i < right) quickSort(arr, i, right);
}

// Генерація випадкових значень
template<typename T>
T generateRandom() {
  return (T)random(0, 10000);
}

template<>
float generateRandom<float>() {
  return (float)random(0,10000)/3.0;
}

template<>
double generateRandom<double>() {
  return (double)random(0,10000)/3.0;
}

// Основний тест
template<typename T>
void runTest(int size, String typeName) {

  T* data = new T[size];

  // 1. Генерація для QuickSort
  for (int i = 0; i < size; i++)
    data[i] = generateRandom<T>();

  uint32_t startQS = micros();
  quickSort(data, 0, size - 1);
  uint32_t endQS = micros();

  // 2. ВАЖЛИВО: Перезаповнюємо масив випадковими даними для дерева!
  for (int i = 0; i < size; i++)
    data[i] = generateRandom<T>();

  Node<T>* root = NULL;

  // Вимірюємо реальну вільну пам'ять ДО побудови дерева
  uint32_t freeHeapBeforeBT = ESP.getFreeHeap(); 
  
  uint32_t startBT = micros();
  for (int i = 0; i < size; i++)
    insertIterative(root, data[i]);
  uint32_t endBT = micros();

  // Вимірюємо реальну вільну пам'ять ПІСЛЯ побудови дерева
  uint32_t freeHeapAfterBT = ESP.getFreeHeap();
  uint32_t realBtMem = freeHeapBeforeBT - freeHeapAfterBT;

  Serial.printf("%-7s | %-5d | %-10lu | %-10lu | %-8d | %-8lu\n",
                typeName.c_str(),
                size,
                (unsigned long)(endQS - startQS),
                (unsigned long)(endBT - startBT),
                (int)(size * sizeof(T)), // Пам'ять масиву можна лишити теоретичною, вона статична
                realBtMem);              // РЕАЛЬНО витрачена пам'ять на дерево з урахуванням overhead

  deleteTreeIterative(root);
  delete[] data;
}

void setup() {

  Serial.begin(115200);
  delay(2000);

  int freqs[] = {240, 160, 80, 40};
  int sizes[] = {50, 100, 500, 1000};

  for (int f : freqs) {

    setCpuFrequencyMhz(f);

    Serial.printf("\n=== FREQUENCY: %d MHz ===\n", getCpuFrequencyMhz());
    Serial.println("Type    | Size  | QS Time(us)| BT Time(us)| QS Mem | BT Mem");

    for (int s : sizes) {

      runTest<int>(s, "int");
      delay(5);

      runTest<char>(s, "char");
      delay(5);

      runTest<float>(s, "float");
      delay(5);

      runTest<double>(s, "double");
      delay(5);
    }
  }

  Serial.println("\nSUCCESS: ALL TESTS DONE.");
}

void loop() {}