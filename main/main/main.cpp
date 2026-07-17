#include <iostream>
#include <fstream>
#include <iomanip>
#include "triangle.h"
#include <windows.h>

using namespace std;

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    ofstream in_file("input.txt");
    double sides[] = { 0.5, 1.2, 2.0, 2.5, 3.5, 1.8, 0.8, 2.2, 1.1, 2.9, 4.0, 1.5, 2.7, 0.6, 2.3 };
    for (double s : sides) in_file << s << " ";
    in_file.close();

    ifstream input("input.txt");
    ofstream output("output.txt");

    if (!input.is_open() || !output.is_open()) {
        cout << "Помилка роботи з файлами!" << endl;
        return 1;
    }

    output << setw(10) << "Сторона" << setw(15) << "Периметр" << setw(15) << "Площа" << endl;

    double a;
    while (input >> a) {
        if (a > 1.0 && a < 3.0) {
            Result res = calculate_triangle(a);
            output << setw(10) << a
                << setw(15) << fixed << setprecision(2) << res.p
                << setw(15) << res.s << endl;
        }
    }

    input.close();
    output.close();

    cout << "Збірка та розрахунок завершені. Результати у файлі output.txt" << endl;

    return 0;
}