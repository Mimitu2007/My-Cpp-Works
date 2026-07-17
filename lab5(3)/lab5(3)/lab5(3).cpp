#include <iostream>

int main() {

    setlocale(LC_ALL, "");

    int n, m;

    std::cout << "Введіть розмір першого масиву x (n): ";
    std::cin >> n;
    std::cout << "Введіть розмір другого масиву y (m): ";
    std::cin >> m;

    if (n <= 0 || m <= 0) {
        std::cout << "Помилка: Розмір масивів має бути більшим за 0!" << std::endl;
        return 1;
    }

    int* x = new int[n];
    int* y = new int[m];

    std::cout << "\nЗаповнення масиву x" << std::endl;
    for (int i = 0; i < n; i++) {
        std::cout << "x[" << i << "] = ";
        std::cin >> x[i];
    }

    std::cout << "\nЗаповнення масиву y" << std::endl;
    for (int i = 0; i < m; i++) {
        std::cout << "y[" << i << "] = ";
        std::cin >> y[i];
    }

    int centralIndex = n / 2;
    int centralElement = x[centralIndex];

    std::cout << "\nЦентральний елемент масиву x (індекс " << centralIndex << "): " << centralElement << std::endl;

    int count = 0;
    for (int i = 0; i < m; i++) {
        if (y[i] == centralElement) {
            count++; 
        }
    }

    std::cout << "Елемент " << centralElement << " зустрічається в масиві y: " << count << " раз(ів)." << std::endl;

    delete[] x;
    delete[] y;

    return 0;
}
