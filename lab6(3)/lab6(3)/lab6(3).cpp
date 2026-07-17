#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <iomanip>

using namespace std;
using namespace std::chrono;

void selectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        swap(arr[i], arr[min_idx]);
    }
}

void shellSort(vector<int>& arr) {
    int n = arr.size();
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j;
            for (j = i; j >= gap && arr[j - gap] > temp; j -= gap) {
                arr[j] = arr[j - gap];
            }
            arr[j] = temp;
        }
    }
}

void countingSort(vector<int>& arr) {
    if (arr.empty()) return;
    int max_val = arr[0];
    for (int i = 1; i < arr.size(); i++) {
        if (arr[i] > max_val) max_val = arr[i];
    }

    vector<int> count(max_val + 1, 0);
    for (int i = 0; i < arr.size(); i++) {
        count[arr[i]]++;
    }

    int index = 0;
    for (int i = 0; i <= max_val; i++) {
        while (count[i] > 0) {
            arr[index++] = i;
            count[i]--;
        }
    }
}

vector<int> generateRandomArray(int size) {
    vector<int> arr(size);
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 10001;
    }
    return arr;
}

int main() {
    setlocale(LC_ALL, "");
    srand(time(0));

    vector<int> sizes = { 500, 1000, 2500, 5000, 7500, 10000, 15000, 20000, 50000, 75000, 100000 };

    cout << left << setw(10) << "N"
        << setw(20) << "Вибором (мкс)"
        << setw(20) << "Шелла (мкс)"
        << setw(20) << "Підрахунком (мкс)" << endl;
    cout << string(70, '-') << endl;

    for (int n : sizes) {
        vector<int> original = generateRandomArray(n);

        vector<int> arr1 = original;
        vector<int> arr2 = original;
        vector<int> arr3 = original;

        auto start = high_resolution_clock::now();
        selectionSort(arr1);
        auto stop = high_resolution_clock::now();
        auto duration1 = duration_cast<microseconds>(stop - start).count();

        start = high_resolution_clock::now();
        shellSort(arr2);
        stop = high_resolution_clock::now();
        auto duration2 = duration_cast<microseconds>(stop - start).count();

        start = high_resolution_clock::now();
        countingSort(arr3);
        stop = high_resolution_clock::now();
        auto duration3 = duration_cast<microseconds>(stop - start).count();

        cout << left << setw(10) << n
            << setw(20) << duration1
            << setw(20) << duration2
            << setw(20) << duration3 << endl;
    }

    return 0;
}