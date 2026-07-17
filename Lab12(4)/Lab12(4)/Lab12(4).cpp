#include <iostream>
#include <string>

using namespace std;

struct Student {
    string name;
    int ticketNumber;
    string taskPart;
};

struct QueueNode {
    Student student;
    QueueNode* next;
};

void addStudent(QueueNode*& BegQ, QueueNode*& EndQ, Student s) {
    QueueNode* p = new QueueNode;
    p->student = s;
    p->next = NULL;
    if (BegQ == NULL) BegQ = p;
    else EndQ->next = p;
    EndQ = p;
}

int main() {
    setlocale(LC_ALL, "Ukrainian");
    QueueNode* BegQ = NULL, * EndQ = NULL;

    addStudent(BegQ, EndQ, { "Мiняйло I.", 101, "Базовий алгоритм" });
    addStudent(BegQ, EndQ, { "Кудрявськiй Д.", 102, "" });
    addStudent(BegQ, EndQ, { "Курилишин Д.", 103, "" });

    cout << "Проведення iспиту" << endl;

    while (BegQ != NULL) {
        QueueNode* current = BegQ;
        cout << "Студент: " << current->student.name << " (Бiлет " << current->student.ticketNumber << ")";
        cout << " | Отримує частину умови: " << current->student.taskPart << endl;
 
        if (current->next != NULL) {
            current->next->student.taskPart = "Модифiкацiя вiд " + current->student.name;
        }

        BegQ = BegQ->next;
        delete current;
    }

    return 0;
}