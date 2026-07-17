#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <math.h>
#include <windows.h>

using namespace std;

// 1) Макроси для коренів квадратного рівняння
#define DISCR(a, b, c) ((b)*(b) - 4*(a)*(c))
#define X1(a, b, d) ((-(b) + sqrt(d)) / (2*(a)))
#define X2(a, b, d) ((-(b) - sqrt(d)) / (2*(a)))

// 2) Макроси для мінімуму функції Ax^2 + Bx + C
#define MIN_X(a, b) (-(b) / (2.0*(a)))
#define MIN_VAL(a, b, c, x) ((a)*(x)*(x) + (b)*(x) + (c))

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    double a = 3, b = 9, c = 5; // Параметри за п.3
    double d = DISCR(a, b, c);
    double x1 = 0, x2 = 0;
    bool hasRoots = false;

    // 3) Обчислити корені та вивести: чорний на білому (Color F0)
    system("Color F0");
    cout << "--- Квадратне рівняння ---" << endl;
    if (d < 0) {
        cout << "Дискримінант від'ємний, коренів немає." << endl;
    }
    else {
        x1 = X1(a, b, d);
        x2 = X2(a, b, d);
        hasRoots = true;
        cout << "x1 = " << x1 << ", x2 = " << x2 << endl;
    }

    // 4) Визначити мінімум та вивести: жовтий на червоному (Color 4E)
    Sleep(2000); // Пауза, щоб встигнути побачити колір
    system("Color 4E");
    double m_x = MIN_X(a, b);
    double m_y = MIN_VAL(a, b, c, m_x);
    cout << "\n--- Мінімум функції ---" << endl;
    cout << "Точка мінімуму x = " << m_x << endl;
    cout << "Значення функції y = " << m_y << endl;

    // 5) Запис у бінарний та текстовий файли
    ofstream txtOut("Lab06-18.txt");
    txtOut << x1 << " " << x2 << " " << m_x << " " << m_y;
    txtOut.close();

    ofstream binOut("Lab06-18.dat", ios::binary);
    binOut.write((char*)&x1, sizeof(x1));
    binOut.write((char*)&x2, sizeof(x2));
    binOut.write((char*)&m_x, sizeof(m_x));
    binOut.write((char*)&m_y, sizeof(m_y));
    binOut.close();

    // 6) Зчитати дані та вивести: блакитний на жовтому (Color E3)
    Sleep(2000);
    system("Color E3");
    cout << "\n--- Зчитування даних з файлів ---" << endl;

    double rx1, rx2, rmx, rmy;
    ifstream binIn("Lab06-18.dat", ios::binary);
    binIn.read((char*)&rx1, sizeof(rx1));
    binIn.read((char*)&rx2, sizeof(rx2));
    binIn.read((char*)&rmx, sizeof(rmx));
    binIn.read((char*)&rmy, sizeof(rmy));
    binIn.close();

    cout << "Дані з бінарного файлу: " << rx1 << ", " << rx2 << ", " << rmx << ", " << rmy << endl;

    return 0;
}