#include <iostream>

using namespace std;

struct Node {
    int data;
    Node* next;
};

void enqueue(Node*& BegQ, Node*& EndQ, int val) {
    Node* p = new Node;
    p->data = val;
    p->next = NULL;
    if (BegQ == NULL) BegQ = p;
    else EndQ->next = p;
    EndQ = p;
}

int main() {
    setlocale(LC_ALL, "Ukrainian");
    Node* P1 = NULL, * P2 = NULL;

    int vals[] = { 1, 3, 5, 4, 7 };
    for (int v : vals) enqueue(P1, P2, v);

    cout << "Початкова черга: 1 -> 3 -> 5 -> 4 -> 7" << endl;
    cout << "Початковi адреси: P1=" << P1 << ", P2=" << P2 << endl << endl;

    cout << "Вилученi елементи: ";
    while (P1 != NULL && P1->data % 2 != 0) {
        Node* temp = P1;
        cout << temp->data << " ";
        P1 = P1->next;
        if (P1 == NULL) P2 = NULL;
        delete temp; 
    }

    cout << "\n\nНовi адреси початку та кiнця:" << endl;
    if (P1 == NULL) {
        cout << "P1 = nil, P2 = nil" << endl; 
    }
    else {
        cout << "P1 = " << P1 << " (значення: " << P1->data << ")" << endl;
        cout << "P2 = " << P2 << endl;
    }

    return 0;
}
