#include <iostream>
#include <cstring>
#include <windows.h>

using namespace std;

class Planet {
    friend void compareMass(const Planet& p1, const Planet& p2);

private:
    char name[50];       
    double radius;      
    double mass;         
    char system[50];     

    static int planetCount;

public:
    Planet() {
        strcpy_s(name, "Unknown");
        radius = 0.0;
        mass = 0.0;
        strcpy_s(system, "Unknown");
        planetCount++;
    }

    Planet(const char* n, double r, double m, const char* s) {
        strcpy_s(name, n);
        radius = r;
        mass = m;
        strcpy_s(system, s);
        planetCount++;
    }

    Planet(const Planet& other) {
        strcpy_s(name, other.name);
        radius = other.radius;
        mass = other.mass;
        strcpy_s(system, other.system);
        planetCount++;
    }

    ~Planet() {
        planetCount--;
    }

    const char* getName() const { return name; }
    double getRadius() const { return radius; }
    double getMass() const { return mass; }
    const char* getSystem() const { return system; }

    void setName(const char* n) { strcpy_s(name, n); }
    void setRadius(double r) { radius = r; }
    void setMass(double m) { mass = m; }
    void setSystem(const char* s) { strcpy_s(system, s); }

    static int getPlanetCount() {
        return planetCount;
    }

    void displayInfo() const {
        cout << "Планета: " << name << " | Система: " << system
            << " | Радіус: " << radius << " км | Маса: " << mass << " кг" << endl;
    }
};

int Planet::planetCount = 0;

void compareMass(const Planet& p1, const Planet& p2) {
    cout << "\nПорівняння мас:" << endl;
    if (p1.mass > p2.mass)
        cout << p1.name << " масивніша за " << p2.name << endl;
    else if (p1.mass < p2.mass)
        cout << p2.name << " масивніша за " << p1.name << endl;
    else
        cout << "Маси планет рівні" << endl;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "Початкова кількість планет: " << Planet::getPlanetCount() << endl;

    Planet earth("Земля", 6371, 5.97e24, "Сонячна"); 
    Planet mars; 
    mars.setName("Марс");
    mars.setRadius(3389);
    mars.setMass(0.642e24);
    mars.setSystem("Сонячна");

    Planet copyEarth = earth; 

    earth.displayInfo();
    mars.displayInfo();
    copyEarth.displayInfo();

    cout << "Кількість планет після створення: " << Planet::getPlanetCount() << endl;

    compareMass(earth, mars);

    return 0;
}
