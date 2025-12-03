#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <cmath>
using namespace std;
using namespace chrono;

struct Metrics {
    long long comparisons = 0;
    long long swaps = 0;
    double timeTaken = 0;
};

void bubbleSort(vector<int> arr, Metrics &m) {
    auto start = high_resolution_clock::now();
    int n = arr.size();
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            m.comparisons++;
            if (arr[j] > arr[j+1]) {
                swap(arr[j], arr[j+1]);
                m.swaps++;
            }
        }
    }
    auto end = high_resolution_clock::now();
    m.timeTaken = duration<double, milli>(end - start).count();
}

void insertionSort(vector<int> arr, Metrics &m) {
    auto start = high_resolution_clock::now();
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && (++m.comparisons && arr[j] > key)) {
            arr[j+1] = arr[j];
            j--;
            m.swaps++;
        }
        arr[j+1] = key;
    }
    auto end = high_resolution_clock::now();
    m.timeTaken = duration<double, milli>(end - start).count();
}

void quickSortHelper(vector<int>& arr, int low, int high, Metrics &m) {
    if (low < high) {
        int pivot = arr[high];
        int i = low - 1;
        for (int j = low; j < high; j++) {
            m.comparisons++;
            if (arr[j] < pivot) {
                i++;
                swap(arr[i], arr[j]);
                m.swaps++;
            }
        }
        swap(arr[i+1], arr[high]);
        m.swaps++;
        int pi = i+1;
        quickSortHelper(arr, low, pi-1, m);
        quickSortHelper(arr, pi+1, high, m);
    }
}

void quickSort(vector<int> arr, Metrics &m) {
    auto start = high_resolution_clock::now();
    quickSortHelper(arr, 0, arr.size()-1, m);
    auto end = high_resolution_clock::now();
    m.timeTaken = duration<double, milli>(end - start).count();
}

void shellSort(vector<int> arr, Metrics &m) {
    auto start = high_resolution_clock::now();
    int n = arr.size();
    for (int gap = n/2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j;
            for (j = i; j >= gap && (++m.comparisons && arr[j-gap] > temp); j -= gap) {
                arr[j] = arr[j-gap];
                m.swaps++;
            }
            arr[j] = temp;
        }
    }
    auto end = high_resolution_clock::now();
    m.timeTaken = duration<double, milli>(end - start).count();
}

int getMax(vector<int>& arr, Metrics &m) {
    int mx = arr[0];
    for (int i = 1; i < arr.size(); i++) {
        m.comparisons++;
        if (arr[i] > mx) mx = arr[i];
    }
    return mx;
}

void countSort(vector<int>& arr, int exp, Metrics &m) {
    int n = arr.size();
    vector<int> output(n);
    int count[10] = {0};

    for (int i = 0; i < n; i++)
        count[(arr[i] / exp) % 10]++;

    for (int i = 1; i < 10; i++)
        count[i] += count[i-1];

    for (int i = n-1; i >= 0; i--) {
        output[count[(arr[i] / exp) % 10] - 1] = arr[i];
        count[(arr[i] / exp) % 10]--;
        m.swaps++;
    }

    for (int i = 0; i < n; i++)
        arr[i] = output[i];
}

void radixSort(vector<int> arr, Metrics &m) {
    auto start = high_resolution_clock::now();
    int mmax = getMax(arr, m);
    for (int exp = 1; mmax / exp > 0; exp *= 10)
        countSort(arr, exp, m);
    auto end = high_resolution_clock::now();
    m.timeTaken = duration<double, milli>(end - start).count();
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;
    vector<int> arr(n);
    cout << "Enter elements: ";
    for (int i = 0; i < n; i++) cin >> arr[i];

    Metrics bubble, insertion, quick, shell, radix;

    bubbleSort(arr, bubble);
    insertionSort(arr, insertion);
    quickSort(arr, quick);
    shellSort(arr, shell);
    radixSort(arr, radix);

    vector<int> sortedArr = arr;
    sort(sortedArr.begin(), sortedArr.end());

    cout << "\nSorted Output: ";
    for (int x : sortedArr) cout << x << " ";
    cout << "\n\nPerformance Report:\n";
    cout << left << setw(15) << "Algorithm" 
         << setw(15) << "Comparisons" 
         << setw(15) << "Swaps" 
         << setw(15) << "Time(ms)" << endl;

    cout << setw(15) << "BubbleSort" << setw(15) << bubble.comparisons << setw(15) << bubble.swaps << setw(15) << bubble.timeTaken << endl;
    cout << setw(15) << "InsertionSort" << setw(15) << insertion.comparisons << setw(15) << insertion.swaps << setw(15) << insertion.timeTaken << endl;
    cout << setw(15) << "QuickSort" << setw(15) << quick.comparisons << setw(15) << quick.swaps << setw(15) << quick.timeTaken << endl;
    cout << setw(15) << "ShellSort" << setw(15) << shell.comparisons << setw(15) << shell.swaps << setw(15) << shell.timeTaken << endl;
    cout << setw(15) << "RadixSort" << setw(15) << radix.comparisons << setw(15) << radix.swaps << setw(15) << radix.timeTaken << endl;

    return 0;
}