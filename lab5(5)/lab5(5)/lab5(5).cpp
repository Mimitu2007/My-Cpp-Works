#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iomanip> 

int main() {
    setlocale(LC_ALL, "");

    srand(static_cast<unsigned>(time(0)));

    int n;
    double a1, a2;

    std::cout << "Введіть розмірність матриці N: ";
    std::cin >> n;

    if (n <= 0) {
        std::cout << "Розмірність має бути більше 0!" << std::endl;
        return 1;
    }

    std::cout << "Введіть a1 (початок діапазону): ";
    std::cin >> a1;
    std::cout << "Введіть a2 (кінець діапазону): ";
    std::cin >> a2;

    if (a1 >= a2) {
        std::cout << "Помилка: a1 має бути менше a2!" << std::endl;
        return 1;
    }

    double** A = new double* [n];
    double** L = new double* [n];
    for (int i = 0; i < n; i++) {
        A[i] = new double[n];
        L[i] = new double[n]();
    }

    for (int i = 0; i < n; i++) {
        double lower_bound = std::max(0.001, a1);
        double upper_bound = std::max(lower_bound + 0.1, a2);
        A[i][i] = lower_bound + (double)(rand()) / RAND_MAX * (upper_bound - lower_bound);
    }

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {

            double max_abs = sqrt(A[i][i] * A[j][j]) * 0.9;

            double current_min = std::max(a1, -max_abs);
            double current_max = std::min(a2, max_abs);

            if (current_min > current_max) {
                A[i][j] = 0;
            }
            else {
                A[i][j] = current_min + (double)(rand()) / RAND_MAX * (current_max - current_min);
            }
            A[j][i] = A[i][j];
        }
    }

    std::cout << "\nЗгенерована матриця A" << std::endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            std::cout << std::setw(10) << std::setprecision(4) << A[i][j] << " ";
        }
        std::cout << std::endl;
    }

    bool isPositiveDefinite = true;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j <= i; j++) {
            double sum = 0;
            if (i == j) {
                for (int k = 0; k < i; k++) {
                    sum += L[i][k] * L[i][k];
                }
                double diff = A[i][i] - sum;
                if (diff <= 0) {
                    isPositiveDefinite = false;
                    break;
                }
                L[i][i] = sqrt(diff);
            }
            else { 
                for (int k = 0; k < j; k++) {
                    sum += L[i][k] * L[j][k];
                }
                L[i][j] = (A[i][j] - sum) / L[j][j];
            }
        }
        if (!isPositiveDefinite) break;
    }

    if (!isPositiveDefinite) {
        std::cout << "\nПомилка: Згенерована матриця випадково не вийшла строго позитивно визначеною." << std::endl;
        std::cout << "Спробуйте запустити програму ще раз." << std::endl;
    }
    else {
        std::cout << "\nЗнайдена матриця L" << std::endl;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (j > i) {
                    std::cout << std::setw(10) << 0.0000 << " ";
                }
                else {
                    std::cout << std::setw(10) << std::setprecision(4) << L[i][j] << " ";
                }
            }
            std::cout << std::endl;
        }
    }

    for (int i = 0; i < n; i++) {
        delete[] A[i];
        delete[] L[i];
    }
    delete[] A;
    delete[] L;

    return 0;
}
