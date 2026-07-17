#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {
    setlocale(LC_ALL, "");

    int n;
    cout << "Введiть кiлькiсть елементiв масиву n: ";
    cin >> n;

    if (n <= 0) return 1;

    double* arr = new double[n];
    cout << "Введiть " << n << " дiйсних чисел:" << endl;
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    double max_val = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
    }
    cout << "\nМаксимальний елемент: " << max_val << endl;

    double* temp = new double[n];
    int idx = 0;

    double allowed_diff = 0.2 * abs(max_val);

    for (int i = 0; i < n; i++) {
        if (abs(max_val - arr[i]) <= allowed_diff) {
            temp[idx++] = arr[i];
        }
    }

    for (int i = 0; i < n; i++) {
        if (abs(max_val - arr[i]) > allowed_diff) {
            temp[idx++] = arr[i];
        }
    }

    for (int i = 0; i < n; i++) {
        arr[i] = temp[i];
    }

    cout << "Перетворений масив:" << endl;
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    delete[] arr;
    delete[] temp;

    return 0;
}
