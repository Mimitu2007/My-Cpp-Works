#include <iostream>

int main() {

    setlocale(LC_ALL, "");

    int n;

    std::cout << "Введіть розмір масивів (n): ";
    std::cin >> n;

    if (n <= 0) {
        std::cout << "Помилка: Розмір масиву має бути більшим за 0!" << std::endl;
        return 1;
    }

    int* x = new int[n];
    int* y = new int[n];

    std::cout << "\nЗаповнення масиву x" << std::endl;
    for (int i = 0; i < n; i++) {
        std::cout << "x[" << i << "] = ";
        std::cin >> x[i];
    }

    int count = 0;

    for (int i = 0; i < n; i++) {
        if (x[i] < 0) {
            y[count] = x[i] * 2;
            count++;
        }
    }

    std::cout << "\nРезультат (масив y)" << std::endl;
    if (count == 0) {
        std::cout << "У початковому масиві не було негативних елементів." << std::endl;
    }
    else {
        std::cout << "Елементи: ";
        for (int i = 0; i < count; i++) {
            std::cout << y[i] << " ";
        }
        std::cout << std::endl;
    }

    delete[] x;
    delete[] y;

    return 0;
}
