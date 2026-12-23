#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>
#ifdef _WIN32
extern "C" int __stdcall SetConsoleCP(unsigned int);
extern "C" int __stdcall SetConsoleOutputCP(unsigned int);
#endif
using namespace std;

// Лаб_1. Стек (вариант 5): перевод выражения из инфиксной формы в префиксную.

struct CharNode {
    char ch;
    CharNode* next;
};

void push(CharNode*& top, char c) { top = new CharNode{c, top}; }
char pop(CharNode*& top) {
    char c = top->ch;
    CharNode* tmp = top;
    top = top->next;
    delete tmp;
    return c;
}

int prio(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

string infixToPrefix(string expr) {
    // 1. Разворачиваем строку и меняем местами '(' и ')'
    reverse(expr.begin(), expr.end());
    for (char& c : expr) {
        if (c == '(') c = ')';
        else if (c == ')') c = '(';
    }

    // 2. Строим постфиксную запись для развёрнутой строки (алгоритм Дейкстры)
    CharNode* st = nullptr;
    string out;
    for (char c : expr) {
        if (isspace((unsigned char)c)) continue;
        if (isalnum((unsigned char)c)) {
            out += c;
        } else if (c == '(') {
            push(st, c);
        } else if (c == ')') {
            while (st && st->ch != '(') out += pop(st);
            if (st) pop(st);
        } else {
            while (st && prio(st->ch) > prio(c)) out += pop(st);
            push(st, c);
        }
    }
    while (st) out += pop(st);

    // 3. Снова разворачиваем результат -> получаем префиксную форму
    reverse(out.begin(), out.end());
    return out;
}

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    string expr;
    cout << "Введите инфиксное выражение (например, (a+b)*(c-d)): ";
    getline(cin, expr);
    if (expr.empty()) expr = "(a+b)*(c-d)";

    cout << "Инфиксная:  " << expr << "\n";
    cout << "Префиксная: " << infixToPrefix(expr) << "\n";
    return 0;
}
