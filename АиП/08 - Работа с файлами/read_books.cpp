#include <iostream>
#include <cstdio>
#ifdef _WIN32
extern "C" int __stdcall SetConsoleCP(unsigned int);
extern "C" int __stdcall SetConsoleOutputCP(unsigned int);
#endif
using namespace std;

// АиП, Лабораторная 8 — Приложение 2 (вариант 5)
// Чтение структур «Книга» из текстового файла books.txt в односвязный список

struct Book {
    char author[60];
    char title[80];
    char publisher[50];
    int year;
    int pages;
};

struct Node {
    Book data;
    Node* next;
};

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    FILE* f = fopen("books.txt", "r");
    if (!f) {
        cout << "Файл books.txt не найден. Сначала запустите write_books.exe!\n";
        return 1;
    }

    Node* head = nullptr;
    Node* tail = nullptr;
    Book b{};
    while (fscanf(f, "%59s %79s %49s %d %d", b.author, b.title, b.publisher, &b.year, &b.pages) == 5) {
        Node* node = new Node{b, nullptr};
        if (!head) head = tail = node;
        else { tail->next = node; tail = node; }
    }
    fclose(f);

    cout << "Книги из books.txt:\n";
    int idx = 1;
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        cout << idx++ << ". " << cur->data.author << " — " << cur->data.title
             << " (" << cur->data.publisher << ", " << cur->data.year
             << ", " << cur->data.pages << " стр.)\n";
    }

    while (head) {
        Node* tmp = head;
        head = head->next;
        delete tmp;
    }
    return 0;
}
