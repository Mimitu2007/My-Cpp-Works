#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <clocale>

using namespace std;

struct Truck {
    int id;
    string brand;       
    int year;             
    double capacity;      
    string bodyType;      
    string regNumber;     
};

struct TruckNode {
    Truck data;
    TruckNode* next;
    TruckNode(Truck t) : data(t), next(nullptr) {}
};

class TruckList {
    TruckNode* head;

public:
    TruckList() : head(nullptr) {}

    void add(Truck t) {
        TruckNode* newNode = new TruckNode(t);
        newNode->next = head;
        head = newNode;
    }

    void display(const Truck& t) {
        cout << "ID: " << t.id << " | " << t.brand << " (" << t.year << ") | "
            << t.capacity << "т | Кузов: " << t.bodyType << " | Номер: " << t.regNumber << endl;
    }

    void filterByBrand(string brand) {
        cout << "\n--- Вантажівки марки " << brand << " ---" << endl;
        TruckNode* curr = head;
        while (curr) {
            if (curr->data.brand == brand) display(curr->data);
            curr = curr->next;
        }
    }

    void filterByBodyAndAge(string type, int n) {
        int currentYear = 2026; 
        cout << "\n--- Кузов: " << type << ", експлуатація > " << n << " років ---" << endl;
        TruckNode* curr = head;
        while (curr) {
            if (curr->data.bodyType == type && (currentYear - curr->data.year) > n) {
                display(curr->data);
            }
            curr = curr->next;
        }
    }

    void filterByCapacityAndReg(double cap, string sub) {
        cout << "\n--- Вантажопідйомність " << cap << "т та номер з '" << sub << "' ---" << endl;
        TruckNode* curr = head;
        while (curr) {
            if (curr->data.capacity == cap && curr->data.regNumber.find(sub) != string::npos) {
                display(curr->data);
            }
            curr = curr->next;
        }
    }

    void sortedByYear(int yearLimit) {
        cout << "\n--- Випущені після " << yearLimit << " року (відсортовано) ---" << endl;
        vector<Truck> temp;
        TruckNode* curr = head;
        while (curr) {
            if (curr->data.year > yearLimit) temp.push_back(curr->data);
            curr = curr->next;
        }
        sort(temp.begin(), temp.end(), [](const Truck& a, const Truck& b) {
            return a.brand < b.brand;
            });
        for (const auto& t : temp) display(t);
    }

    void findByReg(string reg) {
        cout << "\n--- Пошук за номером: " << reg << " ---" << endl;
        TruckNode* curr = head;
        while (curr) {
            if (curr->data.regNumber == reg) {
                display(curr->data);
                return;
            }
            curr = curr->next;
        }
        cout << "Автомобіль не знайдено." << endl;
    }
};

int main() {
    setlocale(LC_ALL, "Ukrainian");
    TruckList list;

    list.add({ 1, "Volvo", 2015, 20.0, "Тент", "AA1234BB" });
    list.add({ 2, "MAN", 2020, 15.5, "Рефрижератор", "AI5678CI" });
    list.add({ 3, "Volvo", 2022, 20.0, "Самоскид", "AA9988BC" });
    list.add({ 4, "Scania", 2010, 25.0, "Тент", "AM4455KK" });

    list.filterByBrand("Volvo");                     
    list.filterByBodyAndAge("Тент", 10);             
    list.filterByCapacityAndReg(20.0, "99");         
    list.sortedByYear(2018);                        
    list.findByReg("AI5678CI");                     

    return 0;
}