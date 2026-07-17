#include <iostream>
#include <string>

using namespace std;

class B {
    int b;
public:
    B(int x) : b(x) { cout << "Constructor B\n"; }
    ~B() { cout << "Destructor B\n"; }
    void show_B() { cout << "B::b = " << b << endl; }
};

class D1 : protected B {
    int d1;
public:
    D1(int x, int y) : B(y), d1(x) { cout << "Constructor D1\n"; }
    ~D1() { cout << "Destructor D1\n"; }
    void show_D1() { cout << "D1::d1 = " << d1 << endl; show_B(); }
};

class D2 : public B {
    int d2;
public:
    D2(int x, int y) : B(y), d2(x) { cout << "Constructor D2\n"; }
    ~D2() { cout << "Destructor D2\n"; }
    void show_D2() { cout << "D2::d2 = " << d2 << endl; show_B(); }
};

class D3 : public D1, public D2 {
    int d3;
public:
    D3(int x, int y, int z, int i, int j) : D1(y, z), D2(i, j), d3(x) { cout << "Constructor D3\n"; }
    ~D3() { cout << "Destructor D3\n"; }
    void show_D3() { cout << "D3::d3 = " << d3 << endl; show_D1(); show_D2(); }
};

int main() {
    cout << "--- Testing D3 ---" << endl;
    D3 temp(1, 10, 100, 20, 200);
    temp.show_D3();
    return 0;
}