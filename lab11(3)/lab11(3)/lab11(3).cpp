#include <iostream>
#include <clocale>

using namespace std;
 
struct CircleNode {
    int val;
    CircleNode* next;
    CircleNode(int v) : val(v), next(nullptr) {}
};

int josephusTask(int n, int k) {
    if (n <= 0) return -1;
    if (n == 1) return 1;
 
    CircleNode* head = new CircleNode(1);
    CircleNode* prev = head;
    for (int i = 2; i <= n; i++) {
        prev->next = new CircleNode(i);
        prev = prev->next;
    }
    prev->next = head;  

    CircleNode* curr = head;
    CircleNode* prevNode = prev;

    cout << "Порядок видалення:" << endl;
    while (curr->next != curr) {
        for (int count = 1; count < k; count++) {
            prevNode = curr;
            curr = curr->next;
        }

        prevNode->next = curr->next;
        cout << "Видалено: " << curr->val << endl;
        delete curr;

        curr = prevNode->next;
    }

    int result = curr->val;
    delete curr; 
    return result; 
}

int main() {
    setlocale(LC_ALL, "Ukrainian");

    int n, k;
    cout << "Введiть кiлькiсть елементiв (n): ";
    cin >> n;
    cout << "Введiть крок видалення (k): ";
    cin >> k;

    int last = josephusTask(n, k);

    if (last != -1) {
        cout << "\nЗалишився один елемент: " << last << endl;
    }

    return 0;
}