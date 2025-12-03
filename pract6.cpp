#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

//--------------------------------------
// Linear Search
//--------------------------------------
int linearSearch(const vector<int>& arr, int key, int &comparisons) {
    comparisons = 0;
    for (int i = 0; i < arr.size(); i++) {
        comparisons++;
        if (arr[i] == key) return i;
    }
    return -1;
}

//--------------------------------------
// Sentinel Search
//--------------------------------------
int sentinelSearch(vector<int> arr, int key, int &comparisons) {
    comparisons = 0;
    int n = arr.size();
    int last = arr[n-1];
    arr[n-1] = key;   // Set sentinel

    int i = 0;
    while (arr[i] != key) {
        comparisons++;
        i++;
    }

    comparisons++;    // for last comparison restoring check
    arr[n-1] = last;

    if (i < n - 1 || arr[n-1] == key) return i;
    return -1;
}

//--------------------------------------
// Binary Search (sorted array required)
//--------------------------------------
int binarySearch(const vector<int>& arr, int key, int &comparisons) {
    comparisons = 0;
    int low = 0, high = arr.size() - 1;

    while (low <= high) {
        comparisons++;
        int mid = (low + high) / 2;

        if (arr[mid] == key) return mid;
        else if (arr[mid] < key) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

// Utility function for Fibonacci Search
int myMin(int x, int y) { return (x <= y) ? x : y; }

//--------------------------------------
// Fibonacci Search (sorted array required)
//--------------------------------------
int fibonacciSearch(const vector<int>& arr, int key, int &comparisons) {
    comparisons = 0;
    int n = arr.size();
    
    int fibMMm2 = 0, fibMMm1 = 1, fibM = fibMMm2 + fibMMm1;

    // Generate smallest Fibonacci >= n
    while (fibM < n) {
        fibMMm2 = fibMMm1;
        fibMMm1 = fibM;
        fibM = fibMMm1 + fibMMm2;
    }

    int offset = -1;

    while (fibM > 1) {
        int i = myMin(offset + fibMMm2, n - 1);
        comparisons++;

        if (arr[i] < key) {
            fibM = fibMMm1;
            fibMMm1 = fibMMm2;
            fibMMm2 = fibM - fibMMm1;
            offset = i;
        } 
        else if (arr[i] > key) {
            fibM = fibMMm2;
            fibMMm1 = fibMMm1 - fibMMm2;
            fibMMm2 = fibM - fibMMm1;
        } 
        else return i;
    }

    if (fibMMm1 && arr[offset + 1] == key) {
        comparisons++;
        return offset + 1;
    }
    return -1;
}

//--------------------------------------
// Main Program
//--------------------------------------
int main() {
    int n, choice, key;
    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> arr(n);
    cout << "Enter elements: ";
    for (int i = 0; i < n; i++) cin >> arr[i];

    do {
        cout << "\n----- MENU -----\n";
        cout << "1. Linear Search\n";
        cout << "2. Sentinel Search\n";
        cout << "3. Binary Search (Sorted)\n";
        cout << "4. Fibonacci Search (Sorted)\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 5) break;

        cout << "Enter key to search: ";
        cin >> key;

        int comparisons = 0, index = -1;

        switch (choice) {
            case 1:
                index = linearSearch(arr, key, comparisons);
                break;

            case 2:
                index = sentinelSearch(arr, key, comparisons);
                break;

            case 3: {
                vector<int> sortedArr = arr;
                sort(sortedArr.begin(), sortedArr.end());
                index = binarySearch(sortedArr, key, comparisons);
                cout << "(Search performed on sorted array)\n";
                break;
            }

            case 4: {
                vector<int> sortedArr = arr;
                sort(sortedArr.begin(), sortedArr.end());
                index = fibonacciSearch(sortedArr, key, comparisons);
                cout << "(Search performed on sorted array)\n";
                break;
            }
        }

        cout << (index == -1 ? "Not Found" : "Found at index " + to_string(index)) << endl;
        cout << "Comparisons: " << comparisons << endl;

    } while (choice != 5);

    return 0;
}
