#include <iostream>
#include <string>

using namespace std;

struct Monitor {
    string model;
    double diagonal;
    double price;
};

struct Stack {
    Monitor inf;
    Stack* next;
};

void push(Stack*& Top, Monitor val) {
    Stack* q = new Stack;
    q->inf = val;
    q->next = Top;
    Top = q;
}

void pop(Stack*& Top) {
    if (!Top) return;
    Stack* p = Top;
    Top = Top->next;
    delete p;
}

void printStack(Stack* Top) {
    if (!Top) {
        cout << "Стек порожнiй" << endl;
        return;
    }
    Stack* curr = Top;
    while (curr) {
        cout << "|" << curr->inf.model << " " << curr->inf.diagonal << "\"| -> ";
        curr = curr->next;
    }
    cout << "BOTTOM" << endl;
}

int main() {
    setlocale(LC_ALL, "Ukrainian");

    Stack* Top = NULL;

    push(Top, { "Samsung", 19.5, 3000 });
    push(Top, { "LG Ultra", 27.0, 8500 });
    push(Top, { "Dell", 23.8, 5500 });
    push(Top, { "HP Pro", 18.5, 2200 });
    push(Top, { "Asus ROG", 32.0, 11000 });
    push(Top, { "Acer Nitro", 21.5, 4000 });
    push(Top, { "MSI Optix", 24.0, 7200 });

    cout << "Початковий стан стека" << endl;
    printStack(Top);
    cout << "Адреса вершини (першого елемента): " << Top << endl;

    cout << "\nВидаляємо 2 елементи з вершини" << endl;
    pop(Top);
    pop(Top);

    cout << "Додаємо 2 новi монiтори" << endl;
    push(Top, { "Gigabyte G27", 27.5, 9500 });
    push(Top, { "Philips E-line", 22.0, 4800 });

    cout << "\nСтан стека пiсля манiпуляцiй" << endl;
    printStack(Top);

    int count = 0;
    Stack* temp = Top;
    while (temp) {
        if (temp->inf.diagonal > 20.0) {
            count++;
        }
        temp = temp->next;
    }

    cout << "\nРезультат аналiзу:" << endl;
    cout << "Кiлькiсть монiторiв з дiагоналлю > 20 дюймiв: " << count << endl;

    return 0;
}
