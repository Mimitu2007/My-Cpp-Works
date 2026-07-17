#include <iostream>
#include <cmath>

double calculateY(double x, double c) {
    if (x < 0) {
        return x / (2.0 - x);
    }
    else if (x >= 0 && x <= 1) {
        return 3 * pow(sin(x), 2) + (2.15 * c) / std::abs(tan(x) - 2);
    }
    else {
        return pow(x, 5) + pow(x, 4) + 4 * pow(x, 7.0 / 8.0);
    }
}

void fun1(double x, double c, double& result) {
    result = calculateY(x, c);
}

void fun2(double x, double c, double* result) {
    *result = calculateY(x, c);
}

double fun3(double x, double c) {
    return calculateY(x, c);
}

int main() {
    setlocale(LC_ALL, "");

    double x, c;
    std::cout << "Введіть значення x: ";
    std::cin >> x;
    std::cout << "Введіть значення константи c: ";
    std::cin >> c;

    double res1 = 0, res2 = 0, res3 = 0;

    void (*ptr_fun1)(double, double, double&) = fun1;
    void (*ptr_fun2)(double, double, double*) = fun2;
    double (*ptr_fun3)(double, double) = fun3;

    ptr_fun1(x, c, res1);
    ptr_fun2(x, c, &res2);
    res3 = ptr_fun3(x, c);

    std::cout << "\nРезультати обчислень" << std::endl;
    std::cout << "Результат через посилання (fun1): " << res1 << std::endl;
    std::cout << "Результат через покажчик  (fun2): " << res2 << std::endl;
    std::cout << "Результат як параметр     (fun3): " << res3 << std::endl;

    return 0;
}