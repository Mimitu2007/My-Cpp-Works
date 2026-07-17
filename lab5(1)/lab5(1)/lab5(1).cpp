#include <iostream>

int main() {

    setlocale(LC_ALL, "");

    char a, b;
    std::cout << "Введiть символ для змiнної a: ";
    std::cin >> a;
    std::cout << "Введiть символ для змiнної b: ";
    std::cin >> b;

    std::cout << "\nПочатковi значення" << std::endl;
    std::cout << "a = " << a << ", b = " << b << std::endl;

    char* ptrA = &a;
    char* ptrB = &b;

    char newValue;
    std::cout << "\nВведiть нове значення для змiнної b: ";
    std::cin >> newValue;

    *ptrB = newValue;

    std::cout << "\nПiсля змiни b через вказiвник" << std::endl;
    std::cout << "a = " << a << ", b = " << b << std::endl;

    char temp = *ptrA;
    *ptrA = *ptrB;
    *ptrB = temp;

    std::cout << "\nПiсля обмiну мiсцями через вказiвники" << std::endl;
    std::cout << "a = " << a << ", b = " << b << std::endl;

    return 0;
}
