#include <iostream>
#include <clocale> 

using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

class List {
public:
    Node* head;
    List() : head(nullptr) {}

    void append(int val) {
        Node* newNode = new Node(val);
        if (!head) {
            head = newNode;
            return;
        }
        Node* temp = head;
        while (temp->next) temp = temp->next;
        temp->next = newNode;
    }

    void print() {
        Node* temp = head;
        while (temp) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    void insertListAfterE(int E, List& P1) {
        Node* curr = head;
        while (curr && curr->data != E) {
            curr = curr->next;
        }
        if (curr && P1.head) {
            Node* p1Curr = P1.head;
            Node* copyHead = new Node(p1Curr->data);
            Node* copyTail = copyHead;
            p1Curr = p1Curr->next;
            while (p1Curr) {
                copyTail->next = new Node(p1Curr->data);
                copyTail = copyTail->next;
                p1Curr = p1Curr->next;
            }
            copyTail->next = curr->next;
            curr->next = copyHead;
        }
    }

    void removeDuplicates() {
        Node* curr = head;
        while (curr) {
            Node* runner = curr;
            while (runner->next) {
                if (runner->next->data == curr->data) {
                    Node* duplicate = runner->next;
                    runner->next = runner->next->next;
                    delete duplicate;
                }
                else {
                    runner = runner->next;
                }
            }
            curr = curr->next;
        }
    }

    void printReverse(Node* node) {
        if (!node) return;
        printReverse(node->next);
        cout << node->data << " ";
    }
};

int main() {
    setlocale(LC_ALL, "Ukrainian");

    List P, P1;
    P.append(1); P.append(2); P.append(3); P.append(2); P.append(4);
    P1.append(10); P1.append(20);

    cout << "Список P: "; P.print();
    cout << "Список P1: "; P1.print();

    cout << "\n18-а. Вставка P1 пiсля першого входження 2:" << endl;
    P.insertListAfterE(2, P1);
    P.print();

    cout << "\n18-б. Лише першi входження (видалення дублiкатiв):" << endl;
    P.removeDuplicates();
    P.print();

    cout << "\n18-в. Друк у зворотному порядку: ";
    P.printReverse(P.head);
    cout << endl;

    return 0;
}