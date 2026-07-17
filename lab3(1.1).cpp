#include <iostream>
#include <cmath>
#include <windows.h> 

using namespace std;

double x, y;

void fun_1() {
    y = (x * x) / (2 - x);
}

void fun_2() {
    y = 3 * pow(sin(x), 2) + 2.15 * sqrt(abs(tan(x) - 2));
}

void fun_3() {
    y = pow(x, 5) + pow(x, 4) + 4 * pow(x, 2.0 / 3.0);
}

int main() { 
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    cout << "Введіть значення x: ";
    cin >> x;

    if (x < 0) {
        if (x == 2) {
            cout << "Помилка: значення не входить в область визначення (ділення на 0)." << endl;
            return 1;
        }
        fun_1(); 
    }
    else if (x >= 0 && x <= 1) {
        fun_2();
    }
    else {
        fun_3();
    }

    cout << "Результат y = " << y << endl;

    return 0; 
}