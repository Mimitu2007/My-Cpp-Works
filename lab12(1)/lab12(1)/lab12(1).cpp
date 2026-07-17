#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

struct Processor {
    string name;
    double frequency;
    int cores;
};

struct Queue {
    Processor inf;
    Queue* next;
};

void addToQueue(Queue*& BegQ, Queue*& EndQ, Processor newElem) {
    Queue* p = new Queue;
    p->inf = newElem;
    p->next = NULL;
    if (BegQ == NULL) BegQ = p;
    else EndQ->next = p;
    EndQ = p;
}

void FromQueue(Queue*& BegQ, Queue*& EndQ) {
    if (BegQ == NULL) {
        cout << "Черга порожня!" << endl;
        return;
    }
    Queue* p = BegQ;
    BegQ = BegQ->next;
    if (BegQ == NULL) EndQ = NULL;
    delete p;
}

void printQueue(Queue* BegQ) {
    if (!BegQ) {
        cout << "Черга порожня" << endl;
        return;
    }
    Queue* curr = BegQ;
    while (curr) {
        cout << "[" << curr->inf.name << " | " << curr->inf.frequency << "GHz | " << curr->inf.cores << " cores] -> ";
        curr = curr->next;
    }
    cout << "NULL" << endl;
}

int main() {
    setlocale(LC_ALL, "Ukrainian");

    Queue* BegQ = NULL, * EndQ = NULL;

    Processor baseData[7] = {
        {"Intel i3", 3.4, 2}, {"AMD R5", 3.6, 6}, {"Intel i9", 5.2, 16},
        {"Pentium", 2.0, 1}, {"Ryzen 3", 3.1, 4}, {"Apple M2", 3.4, 8}, {"Celeron", 1.1, 1}
    };

    for (int i = 0; i < 7; i++) {
        addToQueue(BegQ, EndQ, baseData[i]);
    }

    cout << "Початкова черга" << endl;
    printQueue(BegQ);
    cout << "Адреса першого елемента: " << BegQ << endl;

    cout << "\nБагатоядернi процесори (ядер > 1):" << endl;
    Queue* temp = BegQ;
    while (temp) {
        if (temp->inf.cores > 1) {
            cout << "- " << temp->inf.name << " (" << temp->inf.cores << " ядер)" << endl;
        }
        temp = temp->next;
    }

    FromQueue(BegQ, EndQ);
    FromQueue(BegQ, EndQ);

    cout << "\nЧерга пiсля видалення 2-х елементiв" << endl;
    printQueue(BegQ);

    Processor newProc = { "Intel i7", 4.8, 12 };
    addToQueue(BegQ, EndQ, newProc);

    cout << "\nЧерга пiсля додавання нового процесора" << endl;
    printQueue(BegQ);

    return 0;
}
