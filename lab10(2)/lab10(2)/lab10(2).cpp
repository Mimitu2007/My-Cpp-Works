#include <iostream>
#include <string>

using namespace std;

class Planet {
public:
    virtual ~Planet() {}
    virtual void ReportAboutMovement() const = 0;
    virtual void ReportAboutLife() const = 0;
};

class Earth : public Planet {
public:
    void ReportAboutMovement() const override {
        cout << "Земля: Рухається по орбiтi навколо Сонця за 365 днiв." << endl;
    }
    void ReportAboutLife() const override {
        cout << "Земля: На планетi вирує рiзноманiтне життя." << endl;
    }
};

class Moon : public Planet {
public:
    void ReportAboutMovement() const override {
        cout << "Miсяць: Рухається навколо Землi як її супутник." << endl;
    }
    void ReportAboutLife() const override {
        cout << "Мiсяць: Життя вiдсутнє (атмосфера занадто тонка)." << endl;
    }
};

int main() {
    setlocale(LC_ALL, "Ukrainian");

    Planet* objects[2];
    objects[0] = new Earth();
    objects[1] = new Moon();

    cout << "Звiт космiчної експедицiї" << endl;
    for (int i = 0; i < 2; i++) {
        objects[i]->ReportAboutMovement();
        objects[i]->ReportAboutLife();
        delete objects[i]; 
    }

    return 0;
}