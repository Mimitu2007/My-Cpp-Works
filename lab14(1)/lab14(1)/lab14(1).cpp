#include <iostream>
#include <string>
#include <cmath>
#include <chrono>
#include <windows.h>

using namespace std;

struct HashEntry {
    string data;
    int state; 

    HashEntry() : data(""), state(0) {}
};

class HashTable {
private:
    HashEntry* table;
    int M;
    double d;

    int generateKey(const string& str) {
        int key = 0;
        for (char c : str) {
            key += static_cast<int>(c);
        }
        return key;
    }

    int hashFunction(int k) {
        double kd = k * d;
        double frac = kd - floor(kd);
        return static_cast<int>(floor(M * frac));
    }

public:
    HashTable(int size) {
        M = size;
        table = new HashEntry[M];
        d = (sqrt(5.0) - 1.0) / 2.0;
    }

    ~HashTable() {
        delete[] table;
    }

    void insert(const string& str) {
        int key = generateKey(str);
        int index = hashFunction(key);
        int startIndex = index;

        while (table[index].state == 1) {
            if (table[index].data == str) {
                cout << "Елемент '" << str << "' вже існує в таблиці.\n";
                return;
            }

            cout << "  [Колізія!] Індекс " << index << " зайнятий словом '"
                << table[index].data << "'. Шукаємо далі для '" << str << "'...\n";

            index = (index + 1) % M;

            if (index == startIndex) {
                cout << "Хеш-таблиця переповнена!\n";
                return;
            }
        }

        table[index].data = str;
        table[index].state = 1;
        cout << "Вставлено '" << str << "' за індексом " << index << "\n";
    }

    bool search(const string& str) {
        int key = generateKey(str);
        int index = hashFunction(key);
        int startIndex = index;

        while (table[index].state != 0) {
            if (table[index].state == 1 && table[index].data == str) {
                return true;
            }
            index = (index + 1) % M;
            if (index == startIndex) {
                break;
            }
        }
        return false;
    }

    void remove(const string& str) {
        int key = generateKey(str);
        int index = hashFunction(key);
        int startIndex = index;

        while (table[index].state != 0) {
            if (table[index].state == 1 && table[index].data == str) {
                table[index].state = 2; 
                cout << "Елемент '" << str << "' видалено з індексу " << index << "\n";
                return;
            }
            index = (index + 1) % M;
            if (index == startIndex) {
                break;
            }
        }
        cout << "Елемент '" << str << "' не знайдено для видалення.\n";
    }

    void printTable() {
        cout << "\nСтан хеш-таблиці\n";
        for (int i = 0; i < M; i++) {
            if (table[i].state == 1)
                cout << "[" << i << "] -> " << table[i].data << "\n";
            else if (table[i].state == 2)
                cout << "[" << i << "] -> (видалено)\n";
        }
    }
};

bool binarySearch(string arr[], int size, const string& target) {
    int left = 0, right = size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) return true;
        if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return false;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int M = 11;
    HashTable ht(M);

    cout << "Додавання елементів та демонстрація колізій\n";
    ht.insert("кіт");
    ht.insert("тік"); 
    ht.insert("акт");
    ht.insert("собака");
    ht.insert("яблуко");
    ht.insert("банан");

    ht.printTable();

    cout << "\nПошук та видалення\n";
    cout << "Пошук 'акт': " << (ht.search("акт") ? "Знайдено" : "Не знайдено") << "\n";
    ht.remove("акт");
    cout << "Пошук 'акт' після видалення: " << (ht.search("акт") ? "Знайдено" : "Не знайдено") << "\n";

    ht.printTable();

    cout << "\nПорівняння швидкості: Хеш-таблиця vs Бінарний пошук\n";
    string target = "собака";

    auto startHash = chrono::high_resolution_clock::now();
    bool foundHash = ht.search(target);
    auto endHash = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> durationHash = endHash - startHash;

    string sortedArr[] = { "банан", "кіт", "собака", "яблуко" };
    int arrSize = 4;

    auto startBin = chrono::high_resolution_clock::now();
    bool foundBin = binarySearch(sortedArr, arrSize, target);
    auto endBin = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> durationBin = endBin - startBin;

    cout << "Хеш-пошук: " << durationHash.count() << " мікросекунд (Результат: " << foundHash << ")\n";
    cout << "Бінарний пошук: " << durationBin.count() << " мікросекунд (Результат: " << foundBin << ")\n";

    return 0;
}