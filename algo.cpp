#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <iomanip>

using namespace std;
using namespace std::chrono;

// MY INFO 
const string STUDENT_NAME = "Muhammad shahriar jafar";
const string STUDENT_ID   = "C243220";

// INSERTION SORT 
void insertionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// MERGE SORT 
void merge(vector<int>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    vector<int> L(n1), R(n2);
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) { arr[k] = L[i]; i++; }
        else { arr[k] = R[j]; j++; }
        k++;
    }
    while (i < n1) { arr[k] = L[i]; i++; k++; }
    while (j < n2) { arr[k] = R[j]; j++; k++; }
}

void mergeSort(vector<int>& arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// QUICK SORT 
int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) { i++; swap(arr[i], arr[j]); }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// HELPER FUNCTIONS 

vector<int> generateArray(int size) {
    vector<int> arr(size);
    for (int i = 0; i < size; i++)
        arr[i] = rand() % 1000000;
    return arr;
}

bool isSorted(const vector<int>& arr) {
    for (int i = 1; i < (int)arr.size(); i++)
        if (arr[i] < arr[i - 1]) return false;
    return true;
}

string formatTime(double seconds) {
    if (seconds < 0.001)
        return to_string(seconds * 1000000) + " us";
    else if (seconds < 1.0)
        return to_string(seconds * 1000) + " ms";
    else {
        char buffer[50];
        sprintf(buffer, "%.4f s", seconds);
        return string(buffer);
    }
}


int main() {
    srand(time(0));

    int sizes[] = {10, 100, 1000, 10000, 100000};
    int numSizes = 5;

    // Arrays to store results for final table
    double insertionTimes[5];
    double mergeTimes[5];
    double quickTimes[5];

    cout << "=====================================================" << endl;
    cout << "  CSE 2422 - Assignment 1: Sorting Experiment" << endl;
    cout << "=====================================================" << endl;
    cout << "Student Name : " << STUDENT_NAME << endl;
    cout << "Student ID   : " << STUDENT_ID << endl;
    cout << "=====================================================" << endl;
    cout << endl;


    for (int s = 0; s < numSizes; s++) {
        int n = sizes[s];


        vector<int> original = generateArray(n);

        // INSERTION SORT 
        {
            vector<int> arr = original;  // copy
            auto start = high_resolution_clock::now();
            insertionSort(arr);           // NO cout inside
            auto stop = high_resolution_clock::now();
            double elapsed = duration_cast<microseconds>(stop - start).count() / 1000000.0;
            insertionTimes[s] = elapsed;

            // PRINT AFTER SORTING IS COMPLETE
            cout << "Student Name  : " << STUDENT_NAME << endl;
            cout << "Student ID    : " << STUDENT_ID << endl;
            cout << "Algorithm     : Insertion Sort" << endl;
            cout << "Input Size    : " << n << endl;
            cout << "Execution Time: " << formatTime(elapsed) << endl;
            cout << "Verified      : " << (isSorted(arr) ? "PASS" : "FAIL") << endl;
            cout << "-----------------------------------------------------" << endl;
        }

        // MERGE SORT 
        {
            vector<int> arr = original;  // copy
            auto start = high_resolution_clock::now();
            mergeSort(arr, 0, arr.size() - 1);  // NO cout inside
            auto stop = high_resolution_clock::now();
            double elapsed = duration_cast<microseconds>(stop - start).count() / 1000000.0;
            mergeTimes[s] = elapsed;

            // PRINT AFTER SORTING IS COMPLETE
            cout << "Student Name  : " << STUDENT_NAME << endl;
            cout << "Student ID    : " << STUDENT_ID << endl;
            cout << "Algorithm     : Merge Sort" << endl;
            cout << "Input Size    : " << n << endl;
            cout << "Execution Time: " << formatTime(elapsed) << endl;
            cout << "Verified      : " << (isSorted(arr) ? "PASS" : "FAIL") << endl;
            cout << "-----------------------------------------------------" << endl;
        }

        // QUICK SORT 
        {
            vector<int> arr = original;  // copy
            auto start = high_resolution_clock::now();
            quickSort(arr, 0, arr.size() - 1);  // NO cout inside
            auto stop = high_resolution_clock::now();
            double elapsed = duration_cast<microseconds>(stop - start).count() / 1000000.0;
            quickTimes[s] = elapsed;

            // PRINT AFTER SORTING IS COMPLETE
            cout << "Student Name  : " << STUDENT_NAME << endl;
            cout << "Student ID    : " << STUDENT_ID << endl;
            cout << "Algorithm     : Quick Sort" << endl;
            cout << "Input Size    : " << n << endl;
            cout << "Execution Time: " << formatTime(elapsed) << endl;
            cout << "Verified      : " << (isSorted(arr) ? "PASS" : "FAIL") << endl;
            
        }

        cout << endl;
    }

    // PRINT FINAL TABLE
    cout << "=====================================================" << endl;
    cout << "  SUMMARY TABLE" << endl;
    cout << "=====================================================" << endl;
    cout << "Student Name : " << STUDENT_NAME << endl;
    cout << "Student ID   : " << STUDENT_ID << endl;
    cout << endl;

    cout << left << setw(18) << "Algorithm";
    for (int i = 0; i < numSizes; i++)
        cout << right << setw(14) << ("N=" + to_string(sizes[i]));
    cout << endl;

    cout << string(88, '-') << endl;

    cout << left << setw(18) << "Insertion Sort";
    for (int i = 0; i < numSizes; i++)
        cout << right << setw(14) << formatTime(insertionTimes[i]);
    cout << endl;

    cout << left << setw(18) << "Merge Sort";
    for (int i = 0; i < numSizes; i++)
        cout << right << setw(14) << formatTime(mergeTimes[i]);
    cout << endl;

    cout << left << setw(18) << "Quick Sort";
    for (int i = 0; i < numSizes; i++)
        cout << right << setw(14) << formatTime(quickTimes[i]);
    cout << endl;

    return 0;
}

