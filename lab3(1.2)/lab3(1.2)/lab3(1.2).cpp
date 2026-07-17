#include <iostream>
#include <cmath>
#include <windows.h> // Додано для підтримки кирилиці

using namespace std;

// Функції з параметрами [cite: 10, 184]
double fun_1(double x_val) { return (x_val * x_val) / (2 - x_val); }
double fun_2(double x_val) { return 3 * pow(sin(x_val), 2) + 2.15 * sqrt(abs(tan(x_val) - 2)); }
double fun_3(double x_val) { return pow(x_val, 5) + pow(x_val, 4) + 4 * pow(x_val, 2.0 / 3.0); }

int main() {
    // Встановлення кодування для Windows [cite: 48]
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    double x_input, result;
    cout << "Введіть x: ";
    cin >> x_input;

    if (x_input < 0) result = fun_1(x_input);
    else if (x_input <= 1) result = fun_2(x_input);
    else result = fun_3(x_input);

    cout << "Результат: " << result << endl;
    return 0;
}