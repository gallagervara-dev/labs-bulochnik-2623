#include <iostream>
#include <cstdio>
#ifdef _WIN32
extern "C" int __stdcall SetConsoleCP(unsigned int);
extern "C" int __stdcall SetConsoleOutputCP(unsigned int);
#endif
using namespace std;

// АиП, Лабораторная 8 — Приложение 1 (вариант 5)
// Структура «Книга», динамический массив -> запись в текстовый файл books.txt

struct Book {
    char author[60];
    char title[80];
    char publisher[50];
    int year;
    int pages;
};

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    int n;
    cout << "Сколько книг ввести? ";
    cin >> n;
    Book* arr = new Book[n];

    for (int i = 0; i < n; i++) {
        cout << "\nКнига " << (i + 1) << ":\n";
        cout << "  Автор (без пробелов, через _): "; cin >> arr[i].author;
        cout << "  Название (через _): "; cin >> arr[i].title;
        cout << "  Издательство (через _): "; cin >> arr[i].publisher;
        cout << "  Год издания: "; cin >> arr[i].year;
        cout << "  Кол-во страниц: "; cin >> arr[i].pages;
    }

    FILE* f = fopen("books.txt", "w");
    if (!f) {
        cout << "Ошибка открытия books.txt!\n";
        delete[] arr;
        return 1;
    }
    for (int i = 0; i < n; i++) {
        fprintf(f, "%s %s %s %d %d\n",
                arr[i].author, arr[i].title, arr[i].publisher, arr[i].year, arr[i].pages);
    }
    fclose(f);
    delete[] arr;
    cout << "\nСохранено в books.txt: " << n << " книг.\n";
    return 0;
}
