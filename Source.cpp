#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <algorithm>
#include <string>
#include <Windows.h>

using namespace std;
using namespace std::chrono;

// Счетчики
long long comparisons = 0;
long long swaps = 0;

void resetCounters() {
    comparisons = 0;
    swaps = 0;
}

// 1. Пузырьковая сортировка
void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swaps++;
            }
        }
    }
}

// 2. Сортировка выбором
void selectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            swap(arr[i], arr[min_idx]);
            swaps++;
        }
    }
}

// 3. Сортировка вставками
void insertionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        comparisons++;
        while (j >= 0 && arr[j] > key) {
            comparisons++;
            arr[j + 1] = arr[j];
            swaps++;
            j--;
        }
        arr[j + 1] = key;
        if (j + 1 != i) swaps++;
    }
}

// 4. Быстрая сортировка
int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        comparisons++;
        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
            swaps++;
        }
    }
    swap(arr[i + 1], arr[high]);
    swaps++;
    return i + 1;
}

void quickSortHelper(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSortHelper(arr, low, pi - 1);
        quickSortHelper(arr, pi + 1, high);
    }
}

void quickSort(vector<int>& arr) {
    quickSortHelper(arr, 0, arr.size() - 1);
}

// 5. Сортировка слиянием
void merge(vector<int>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<int> L(n1), R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        comparisons++;
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        }
        else {
            arr[k] = R[j];
            j++;
        }
        swaps++;
        k++;
    }

    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
        swaps++;
    }

    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
        swaps++;
    }
}

void mergeSortHelper(vector<int>& arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSortHelper(arr, left, mid);
        mergeSortHelper(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

void mergeSort(vector<int>& arr) {
    mergeSortHelper(arr, 0, arr.size() - 1);
}

// Генерация данных
vector<int> generateRandomArray(int size) {
    vector<int> arr(size);
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1, 10000);

    for (int i = 0; i < size; i++) {
        arr[i] = dis(gen);
    }
    return arr;
}

vector<int> generateSortedArray(int size) {
    vector<int> arr(size);
    for (int i = 0; i < size; i++) {
        arr[i] = i + 1;
    }
    return arr;
}

vector<int> generateReversedArray(int size) {
    vector<int> arr(size);
    for (int i = 0; i < size; i++) {
        arr[i] = size - i;
    }
    return arr;
}

vector<int> generateAlmostSortedArray(int size) {
    vector<int> arr = generateSortedArray(size);
    random_device rd;
    mt19937 gen(rd());

    // Перемешаем 5% элементов
    int swaps_count = max(1, size / 20);
    for (int i = 0; i < swaps_count; i++) {
        int idx1 = gen() % size;
        int idx2 = gen() % size;
        swap(arr[idx1], arr[idx2]);
    }
    return arr;
}

// Проверка отсортированности
bool checkIfSorted(const vector<int>& arr) {
    for (size_t i = 1; i < arr.size(); i++) {
        if (arr[i] < arr[i - 1]) {
            return false;
        }
    }
    return true;
}

// Структура для алгоритма
struct Algorithm {
    string name;
    void (*sortFunc)(vector<int>&);
};

// Тестирование
void testAlgorithm(const string& name, void (*sortFunc)(vector<int>&),
    vector<int> arr, int size, const string& dataType) {

    resetCounters();
    vector<int> arr_copy = arr;

    auto start = high_resolution_clock::now();
    sortFunc(arr_copy);
    auto end = high_resolution_clock::now();

    auto duration = duration_cast<microseconds>(end - start);
    bool is_sorted = checkIfSorted(arr_copy);

    cout << name << " (" << dataType << ", " << size << "): "
        << duration.count() << " мкс, "
        << comparisons << " сравн, "
        << swaps << " обменов, "
        << (is_sorted ? "OK" : "FAIL") << endl;
}

// Основная функция тестирования
void runAllTests() {
    vector<int> sizes = { 100, 500, 1000, 5000 };
    vector<string> dataTypes = { "random", "sorted", "reversed", "almost_sorted" };

    // Алгоритмы для тестирования
    Algorithm algorithms[] = {
        {"Bubble", bubbleSort},
        {"Selection", selectionSort},
        {"Insertion", insertionSort},
        {"Quick", quickSort},
        {"Merge", mergeSort}
    };

    int numAlgorithms = sizeof(algorithms) / sizeof(algorithms[0]);

    for (int i = 0; i < sizes.size(); i++) {
        int size = sizes[i];
        cout << "\n=== РАЗМЕР: " << size << " ===" << endl;

        for (int j = 0; j < dataTypes.size(); j++) {
            string dataType = dataTypes[j];
            cout << "\n--- " << dataType << " ---" << endl;

            vector<int> testArray;
            if (dataType == "random") testArray = generateRandomArray(size);
            else if (dataType == "sorted") testArray = generateSortedArray(size);
            else if (dataType == "reversed") testArray = generateReversedArray(size);
            else if (dataType == "almost_sorted") testArray = generateAlmostSortedArray(size);

            for (int k = 0; k < numAlgorithms; k++) {
                string name = algorithms[k].name;
                void (*algo)(vector<int>&) = algorithms[k].sortFunc;

                // Пропускаем медленные алгоритмы для больших размеров
                if (size > 1000 && (name == "Bubble" || name == "Selection")) {
                    continue;
                }
                testAlgorithm(name, algo, testArray, size, dataType);
            }
        }
    }
}

// Быстрый тест для демонстрации
void quickDemo() {
    cout << "БЫСТРАЯ ДЕМОНСТРАЦИЯ:\n" << endl;

    vector<int> arr = generateRandomArray(20);
    cout << "Исходный массив: ";
    for (int x : arr) cout << x << " ";
    cout << endl;

    resetCounters();
    vector<int> arr_copy = arr;
    bubbleSort(arr_copy);

    cout << "После сортировки: ";
    for (int x : arr_copy) cout << x << " ";
    cout << endl;

    cout << "Сравнений: " << comparisons << ", Обменов: " << swaps << endl;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    cout << "КОМПЛЕКСНОЕ ИССЛЕДОВАНИЕ АЛГОРИТМОВ СОРТИРОВКИ" << endl;
    cout << "=============================================" << endl;

    quickDemo(); 
    runAllTests();

    return 0;
}