#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <windows.h>
#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

void solve_stdio() {
    FILE* f_table = fopen("rjad.rez", "wt");
    FILE* f_info = fopen("info.txt", "wt");
    if (!f_table || !f_info) return;

    fprintf(f_table, "Index\tValue\n");
    int count = 0;
    for (int i = 1; ; i++) {
        double val = pow(i, -3);
        if (val < 0.00001) break;
        fprintf(f_table, "%d\t%.6f\n", i, val);
        count++;
    }
    fprintf(f_info, "Спосіб stdio: Кількість членів = %d\n", count);
    fclose(f_table);
    fclose(f_info);
    cout << "[C-style] Файли rjad.rez та info.txt оновлено. Знайдено членів: " << count << endl;
}

void solve_fstream() {
    ofstream out_table("rjad_cpp.rez");
    ofstream out_info("info_cpp.txt");
    if (!out_table || !out_info) return;

    out_table << "Index\tValue" << endl;
    int count = 0;
    for (int i = 1; ; i++) {
        double val = 1.0 / pow(i, 3);
        if (val < 0.00001) break;
        out_table << i << "\t" << fixed << setprecision(6) << val << endl;
        count++;
    }
    out_info << "Спосіб fstream: Кількість членів = " << count << endl;
    out_table.close();
    out_info.close();
    cout << "[C++ style] Файли rjad_cpp.rez та info_cpp.txt створено. Знайдено членів: " << count << endl;
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    solve_stdio(); 
    solve_fstream(); 

    return 0;
}