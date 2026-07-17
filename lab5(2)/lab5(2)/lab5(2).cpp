#include <iostream>

int main() {

    setlocale(LC_ALL, "");

    bool* ptr1 = new bool;
    bool* ptr2 = new bool;
    bool* ptr3 = new bool;

    *ptr1 = true;
    *ptr2 = false;
    *ptr3 = true;

    std::cout << std::boolalpha;

    std::cout << "Початкові значення" << std::endl;
    std::cout << "Перша: " << *ptr1 << std::endl;
    std::cout << "Друга: " << *ptr2 << std::endl;
    std::cout << "Третя: " << *ptr3 << std::endl;

    bool temp = *ptr1;
    *ptr1 = *ptr3;
    *ptr3 = temp;

    std::cout << "\nПісля обміну (1-ї та 3-ї)" << std::endl;
    std::cout << "Перша: " << *ptr1 << std::endl;
    std::cout << "Друга: " << *ptr2 << std::endl;
    std::cout << "Третя: " << *ptr3 << std::endl;

    delete ptr1;
    delete ptr2;
    delete ptr3;

    return 0;
}