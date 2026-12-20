#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

// ---------- Сортировка вставками (для малых подмассивов) ----------
void insertionSort(vector<int>& a, int low, int high) {
    for (int i = low + 1; i <= high; i++) {
        int key = a[i];
        int j = i - 1;
        while (j >= low && a[j] > key) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

// ---------- Разбиение Ломуто (опорный — последний элемент) ----------
int lomutoPartition(vector<int>& a, int low, int high) {
    int pivot = a[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (a[j] <= pivot) {
            i++;
            swap(a[i], a[j]);
        }
    }
    swap(a[i + 1], a[high]);
    return i + 1;
}

// ---------- QuickSort ----------
void quickSort(vector<int>& a, int low, int high) {
    while (low < high) {
        if (high - low < 16) {
            insertionSort(a, low, high);
            return;
        }
        int p = lomutoPartition(a, low, high);
        // Рекурсия — на меньшую часть, цикл — на большую
        if (p - low < high - p) {
            quickSort(a, low, p - 1);
            low = p + 1;
        }
        else {
            quickSort(a, p + 1, high);
            high = p - 1;
        }
    }
}

// ---------- Пирамидальная сортировка (для IntroSort) ----------
void siftDown(vector<int>& a, int offset, int start, int end) {
    int root = start;
    while (true) {
        int child = 2 * root + 1;
        if (child >= end) break;
        if (child + 1 < end && a[offset + child] < a[offset + child + 1])
            child++;
        if (a[offset + root] < a[offset + child]) {
            swap(a[offset + root], a[offset + child]);
            root = child;
        }
        else {
            break;
        }
    }
}

void heapSort(vector<int>& a, int low, int high) {
    int n = high - low + 1;
    for (int i = n / 2 - 1; i >= 0; i--)
        siftDown(a, low, i, n);
    for (int i = n - 1; i > 0; i--) {
        swap(a[low], a[low + i]);
        siftDown(a, low, 0, i);
    }
}

// ---------- IntroSort ----------
void introSortHelper(vector<int>& a, int low, int high, int depth) {
    while (low < high) {
        if (high - low < 16) {
            insertionSort(a, low, high);
            return;
        }
        if (depth == 0) {
            heapSort(a, low, high);
            return;
        }
        depth--;
        int p = lomutoPartition(a, low, high);
        if (p - low < high - p) {
            introSortHelper(a, low, p - 1, depth);
            low = p + 1;
        }
        else {
            introSortHelper(a, p + 1, high, depth);
            high = p - 1;
        }
    }
}

void introSort(vector<int>& a) {
    int n = a.size();
    if (n < 2) return;
    // depth_limit = 2 * ceil(log2(n))
    int depth = 0;
    int temp = n;
    while (temp > 1) { depth++; temp >>= 1; }
    depth *= 2;
    introSortHelper(a, 0, n - 1, depth);
}

// ---------- Генераторы данных ----------
vector<int> genSorted(int n) {
    vector<int> a(n);
    for (int i = 0; i < n; i++) a[i] = i;
    return a;
}

vector<int> genReverse(int n) {
    vector<int> a(n);
    for (int i = 0; i < n; i++) a[i] = n - 1 - i;
    return a;
}

vector<int> genRandom(int n, mt19937& rng) {
    vector<int> a(n);
    uniform_int_distribution<int> dist(0, n * 10);
    for (int i = 0; i < n; i++) a[i] = dist(rng);
    return a;
}

// ---------- main ----------
int main() {
    setlocale(LC_ALL, "ru");
    const vector<int> sizes = { 10, 20, 50, 100, 200, 500, 1000 };
    const string typeNames[3] = {
        "Прямой порядок", "Обратный порядок", "Случайный"
    };
    const int RUNS = 100;

    mt19937 rng(42);

    ofstream out("sort_comparison.csv");
    // Разделитель — точка с запятой, десятичный разделитель — точка.
    out << "Тип данных;Кол-во элементов;Кол-во прогонов;"
        << "Среднее QuickSort (мс);Среднее IntroSort (мс)\n";

    cout << "Сводная таблица для сравнения двух сортировок" << endl;
    cout << "Размеры входных массивов - от 10 до 1000, 3 типа данных по 100 разных наборов" << endl << endl;

    cout << left << setw(20) << "Тип данных"
        << setw(8) << "Размер"
        << setw(18) << "QuickSort (мс)"
        << setw(18) << "IntroSort (мс)" << "\n";
    cout << string(64, '-') << "\n";

    for (int t = 0; t < 3; t++) {
        for (int size : sizes) {
            double qTotal = 0.0;
            double iTotal = 0.0;

            for (int r = 0; r < RUNS; r++) {
                vector<int> data;
                if (t == 0)      data = genSorted(size);
                else if (t == 1) data = genReverse(size);
                else             data = genRandom(size, rng);

                vector<int> a = data;
                auto start = chrono::high_resolution_clock::now();
                quickSort(a, 0, size - 1);
                auto end = chrono::high_resolution_clock::now();
                qTotal += chrono::duration<double, milli>(end - start).count();

                a = data;
                start = chrono::high_resolution_clock::now();
                introSort(a);
                end = chrono::high_resolution_clock::now();
                iTotal += chrono::duration<double, milli>(end - start).count();
            }

            double qAvg = qTotal / RUNS;
            double iAvg = iTotal / RUNS;

            cout << left << setw(20) << typeNames[t]
                << setw(8) << size
                << setw(18) << fixed << setprecision(4) << qAvg
                << setw(18) << iAvg << "\n";

            out << typeNames[t] << ";" << size << ";" << RUNS << ";"
                << fixed << setprecision(6) << qAvg << ";" << iAvg << "\n";
        }
    }

    out.close();
    cout << "\nФайл сохранён: sort_comparison.csv\n";
    return 0;
}