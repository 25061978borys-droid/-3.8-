#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>

using namespace std;

// Структура даних про абітурієнта
struct Applicant {
    string lastName;
    double score;
    string docType; // "оригінал" або "дублікат"
};

// Вузол двонаправленого списку
struct Node {
    Applicant data;
    Node* next;
    Node* prev;
};

// 1. Додавання елемента в кінець списку
void addToTail(Node*& head, Node*& tail, Applicant data) {
    Node* newNode = new Node{ data, nullptr, tail };
    if (!head) {
        head = tail = newNode;
    }
    else {
        tail->next = newNode;
        tail = newNode;
    }
}

// 2. Друк списку
void printList(Node* head, string title) {
    cout << "\n--- " << title << " ---\n";
    cout << left << setw(15) << "Surename" << setw(10) << "Score" << "Document" << endl;
    Node* curr = head;
    while (curr) {
        cout << left << setw(15) << curr->data.lastName
            << setw(10) << curr->data.score
            << curr->data.docType << endl;
        curr = curr->next;
    }
}

// 3. Створення нового списку рекомендованих (за прохідним балом)
void filterByScore(Node* sourceHead, Node*& resHead, Node*& resTail, double minScore) {
    Node* curr = sourceHead;
    while (curr) {
        if (curr->data.score >= minScore) {
            addToTail(resHead, resTail, curr->data);
        }
        curr = curr->next;
    }
}

// 4. Очищення пам'яті
void clearList(Node*& head, Node*& tail) {
    while (head) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    tail = nullptr;
}

int main() {
    Node* head = nullptr, * tail = nullptr;
    Node* recHead = nullptr, * recTail = nullptr;

    // Демонстраційні дані (замість зчитування з файлу для зручності)
    addToTail(head, tail, { "Ivanov", 185.5, "orginal" });
    addToTail(head, tail, { "Petrov", 160.0, "duplicate" });
    addToTail(head, tail, { "Sidorov", 192.0, "original" });
    addToTail(head, tail, { "Kovalenko", 145.5, "original" });

    printList(head, "Entered list of abriviaturiv");

    double passingScore;
    cout << "\nEnter passage score: ";
    cin >> passingScore;

    filterByScore(head, recHead, recTail, passingScore);
    printList(recHead, "List who passed");

    clearList(head, tail);
    clearList(recHead, recTail);

    return 0;
}