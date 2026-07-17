#include <iostream>
#include <vector>
#include <list>
#include <map>
#include <string>
#include <numeric>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <windows.h> 

class Box {
    double a; 
    double b; 
    double c; 
public:
    Box() : a(0), b(0), c(0) {}
    Box(double a, double b, double c) : a(a), b(b), c(c) {}

    double getVolume() const { return a * b * c; }

    bool operator<(const Box& other) const { return getVolume() < other.getVolume(); }
    bool operator==(const Box& other) const { return a == other.a && b == other.b && c == other.c; }

    void print() const {
        std::cout << a << " x " << b << " x " << c << " (Об'єм: " << getVolume() << ")" << std::endl;
    }
};

class Graduate {
    std::string name; 
    double rating;    
public:
    Graduate() : name(""), rating(0) {}
    Graduate(std::string Name, double Rating) : name(Name), rating(Rating) {}

    bool operator<(const Graduate& other) const { return rating < other.rating; }
    bool operator==(const Graduate& other) const { return name == other.name && rating == other.rating; }

    void addRating(double r) { rating += r; }

    void print() const {
        std::cout << "Випускник: " << name << ", Рейтинг: " << rating << std::endl;
    }
};

void printVector(const std::vector<double>& v, const std::string& name) {
    std::cout << name << ": ";
    for (double val : v) {
        std::cout << val << " ";
    }
    std::cout << std::endl;
}

void printBoxes(const std::vector<Box>& boxes) {
    std::cout << "Список коробок:" << std::endl;
    for (const auto& box : boxes) {
        box.print();
    }
}

void printList(const std::list<double>& l, const std::string& name) {
    std::cout << name << ": ";
    for (double val : l) {
        std::cout << val << " ";
    }
    std::cout << std::endl;
}

void printGraduates(const std::list<Graduate>& grads) {
    std::cout << "Список випускників" << std::endl;
    for (const auto& g : grads) {
        g.print();
    }
}

void printMapData(const std::map<std::string, std::string>& m) {
    std::cout << "Вміст відображення (Країна - Столиця):" << std::endl;
    for (const auto& pair : m) {
        std::cout << pair.first << " - " << pair.second << std::endl;
    }
}

void printWorkers(const std::map<std::string, int>& m) {
    std::cout << "Виробіток працівників:" << std::endl;
    for (const auto& pair : m) {
        std::cout << pair.first << ": " << pair.second << " виробів" << std::endl;
    }
}

void task1_9() {
    std::cout << "\nЗАВДАННЯ 1.9 (vector)\n";
    std::vector<double> v1(10);

    for (int i = 0; i < 10; ++i) {
        v1[i] = -50.0 + (std::rand() % 1001) / 10.0;
    }

    printVector(v1, "Початковий вектор 1");

    double sum = std::accumulate(v1.begin(), v1.end(), 0.0);
    double avg = sum / v1.size();
    std::cout << "Середнє значення: " << avg << std::endl;

    std::vector<double> v2;
    for (double val : v1) {
        if (val > avg) {
            v2.push_back(val);
        }
    }

    if (v1.size() > 8) {
        v1.erase(v1.begin() + 8);
    }

    printVector(v1, "Вектор 1 після видалення 8-го індексу");
    printVector(v2, "Вектор 2 (елементи більші за середнє)");
}

void task2_9() {
    std::cout << "\nЗАВДАННЯ 2.9 (vector + Box)\n";
    std::vector<Box> boxes = {
        Box(1, 2, 63), Box(14, 57, 19), Box(7, 32, 20),
        Box(5, 13, 23), Box(10, 19, 45), Box(9, 9, 9)
    };

    printBoxes(boxes);

    auto max_vol_it = std::max_element(boxes.begin(), boxes.end());
    if (max_vol_it != boxes.end()) {
        std::cout << "\nКоробка з найбільшим об'ємом:" << std::endl;
        max_vol_it->print();
    }
}

void task3_9() {
    std::cout << "\nЗАВДАННЯ 3.9 (list)\n";
    std::list<double> l1;

    for (int i = 0; i < 10; ++i) {
        l1.push_back(-50.0 + (std::rand() % 1001) / 10.0);
    }

    printList(l1, "Початковий список 1");

    double sum = std::accumulate(l1.begin(), l1.end(), 0.0);
    double avg = sum / l1.size();
    std::cout << "Середнє значення: " << avg << std::endl;

    std::list<double> l2;
    for (double val : l1) {
        if (val > avg) {
            l2.push_back(val);
        }
    }

    if (l1.size() > 8) {
        auto it = l1.begin();
        std::advance(it, 8);
        l1.erase(it);
    }

    printList(l1, "Список 1 після видалення 8-го індексу");
    printList(l2, "Список 2 (елементи більші за середнє)");
}

void task4_9() {
    std::cout << "\nЗАВДАННЯ 4.9 (list + Graduate)\n";
    std::list<Graduate> grads = {
        Graduate("Кудрявський", 99), Graduate("Цах", 430),
        Graduate("Курилишин", 70), Graduate("Колодій", 540),
        Graduate("Козлов", 230), Graduate("Кислий", 30)
    };

    printGraduates(grads);

    auto max_it = std::max_element(grads.begin(), grads.end());
    if (max_it != grads.end()) {
        std::cout << "\nМаксимальний рейтинг:" << std::endl;
        max_it->print();
    }

    double increase;
    std::cout << "\nВведіть число для збільшення рейтингу: ";
    std::cin >> increase;

    for (auto& g : grads) {
        g.addRating(increase);
    }

    printGraduates(grads);
}

void task5_9() {
    std::cout << "\nЗАВДАННЯ 5.9 (map - Країни та Столиці)\n";
    std::map<std::string, std::string> m = {
        {"Україна", "Київ"},
        {"Франція", "Париж"},
        {"Німеччина", "Берлін"},
        {"Італія", "Рим"},
        {"Польща", "Варшава"}
    };

    std::string country;
    std::cout << "Введіть країну для пошуку столиці: ";
    std::cin >> country;

    auto it = m.find(country);
    if (it != m.end()) {
        std::cout << "Столиця: " << it->second << std::endl;
    }
    else {
        std::cout << "Такої країни немає. Введіть столицю, щоб додати: ";
        std::string capital;
        std::cin >> capital;
        m[country] = capital;
        std::cout << "Пару успішно додано!" << std::endl;
    }

    printMapData(m);
}

void task6_9() {
    std::cout << "\nЗАВДАННЯ 6.9 (map - Працівники)\n";
    std::map<std::string, int> m = {
        {"Іщенко", 123},
        {"Зарядний", 89},
        {"Семенчук", 108},
        {"Красовий", 132},
        {"Демін", 99},
        {"Адамчук", 111}
    };

    printWorkers(m);

    int totalProducts = 0;
    for (const auto& pair : m) {
        totalProducts += pair.second;
    }

    std::cout << "\nВсього зібрано виробів за тиждень: " << totalProducts << std::endl;
}

int main() {

    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    std::srand(std::time(nullptr));

    task1_9();
    task2_9();
    task3_9();
    task4_9();
    task5_9();
    task6_9();

    return 0;
}
