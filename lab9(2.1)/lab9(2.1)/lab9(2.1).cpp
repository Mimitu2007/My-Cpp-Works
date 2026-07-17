#include <iostream>
#include <string>
#include <windows.h>
#include <clocale>

using namespace std;

class Rental {
private:
    string lastName;
    string passport;
    string phone;
    string bikeBrand;
    int duration;

public:
    Rental() : duration(0) {}
    Rental(string ln, string ps, string ph, string br, int dur)
        : lastName(ln), passport(ps), phone(ph), bikeBrand(br), duration(dur) {
    }

    virtual ~Rental() {}

    virtual void display() const {
        cout << "Прізвище: " << lastName << "\nПаспорт: " << passport
            << "\nТелефон: " << phone << "\nМарка: " << bikeBrand
            << "\nТермін: " << duration << " год." << endl;
    }

    void editDuration(int newDur) {
        duration = newDur;
    }

    string getBrand() const { return bikeBrand; }
};

class SpecializedRental : public Rental {
private:
    double pricePerHour;
    string bikeType;

public:
    SpecializedRental(string ln, string ps, string ph, string br, int dur, double pr, string type)
        : Rental(ln, ps, ph, br, dur), pricePerHour(pr), bikeType(type) {
    }

    void display() const override {
        Rental::display();
        cout << "Тип велосипеда: " << bikeType
            << "\nВартість прокату: " << pricePerHour * 10 << " грн (за 10 год)" << endl;
    }
};

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Ukrainian");
 
    const int SIZE = 3;
    SpecializedRental db[SIZE] = {
        SpecializedRental("Іванов", "АВ123", "050-111", "Giant", 5, 50.0, "Гірський"),
        SpecializedRental("Петров", "СД456", "067-222", "Trek", 3, 40.0, "Міський"),
        SpecializedRental("Сидоров", "ЕФ789", "093-333", "Giant", 10, 55.0, "Шосейний")
    };

    string searchBrand = "Giant";
    cout << "Пошук за маркою: " << searchBrand;

    bool found = false;
    for (int i = 0; i < SIZE; i++) {
        if (db[i].getBrand() == searchBrand) {
            db[i].display();
            found = true;
        }
    }

    if (!found) {
        cout << "Записів не знайдено." << endl;
    }

    system("pause");
    return 0;
}