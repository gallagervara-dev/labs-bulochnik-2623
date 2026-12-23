#include <iostream>
#include <string>
#ifdef _WIN32
extern "C" int __stdcall SetConsoleCP(unsigned int);
extern "C" int __stdcall SetConsoleOutputCP(unsigned int);
#endif
using namespace std;

// Лаб_2. Однонаправленный список / очередь (вариант 5):
// инвертировать список на месте (без дополнительных массивов и списков).

struct Node {
    string surname;
    Node* next;
};

void pushBack(Node*& head, Node*& tail, const string& s) {
    Node* n = new Node{s, nullptr};
    if (!head) head = tail = n;
    else { tail->next = n; tail = n; }
}

void printList(Node* head) {
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        cout << cur->surname << (cur->next ? " -> " : "");
    }
    cout << "\n";
}

// Инверсия на месте: разворачиваем указатели next в обратную сторону
void reverseList(Node*& head) {
    Node* prev = nullptr;
    Node* cur = head;
    while (cur != nullptr) {
        Node* nxt = cur->next; // запоминаем следующий узел
        cur->next = prev;      // разворачиваем стрелку назад
        prev = cur;            // двигаем prev вперёд
        cur = nxt;             // двигаем cur вперёд
    }
    head = prev;
}

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    Node* head = nullptr;
    Node* tail = nullptr;
    pushBack(head, tail, "Иванов");
    pushBack(head, tail, "Петров");
    pushBack(head, tail, "Сидоров");
    pushBack(head, tail, "Булочник");

    cout << "До инверсии:    ";
    printList(head);

    reverseList(head);

    cout << "После инверсии: ";
    printList(head);

    while (head) {
        Node* tmp = head;
        head = head->next;
        delete tmp;
    }
    return 0;
}
