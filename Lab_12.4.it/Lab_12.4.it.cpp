// Lab_12.4.it.cpp
// Ганжа Дмитро
// Лабораторна робота #12.4.it
// Опрацювання кільцевого однонаправленого списку.
// Варіант 11
#include <iostream>
#include <windows.h>
using namespace std;

struct Node {
    int data;
    Node* next;
};

Node* createNode(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = nullptr;
    return newNode;
}

void appendNode(Node*& head, int value) {
    Node* newNode = createNode(value);

    if (head == nullptr) {
        head = newNode;
        head->next = head; // Замикаємо на себе
    }
    else {
        // Шукаємо останній вузол
        Node* temp = head;
        while (temp->next != head) {
            temp = temp->next;
        }
        // Вставляємо новий вузол у кільце
        temp->next = newNode;
        newNode->next = head;
    }
}
void printList(Node* head) {
    if (head == nullptr) {
        cout << "Список порожнiй." << std::endl;
        return;
    }

    Node* temp = head;
    do {
        cout << temp->data << " ";
        temp = temp->next;
    } while (temp != head);
    cout << std::endl;
}

int calculateEvenSum(Node* head) {
    if (head == nullptr) return 0;

    int sum = 0;
    Node* temp = head;

    do {
        if (temp->data % 2 == 0) {
            sum += temp->data;
        }
        temp = temp->next;
    } while (temp != head);

    return sum;
}

void clearList(Node*& head) {
    if (head == nullptr) return;

    // Розриваємо кільце
    Node* last = head;
    while (last->next != head) {
        last = last->next;
    }
    last->next = nullptr;

    Node* temp = head;
    while (temp != nullptr) {
        Node* nextNode = temp->next;
        delete temp;
        temp = nextNode;
    }
    head = nullptr;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);

    Node* listHead = nullptr;
    int values[] = { 3, 8, 15, 4, 10, 7 };
    for (int val : values) {
        appendNode(listHead, val);
    }
    cout << "Сформований кiльцевий список: ";
    printList(listHead);
    int sum = calculateEvenSum(listHead);
    cout << "Сума парних елементiв (iтеративний метод): " << sum << endl;

    clearList(listHead);

    return 0;
}