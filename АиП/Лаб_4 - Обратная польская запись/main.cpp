#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>
#ifdef _WIN32
extern "C" int __stdcall SetConsoleCP(unsigned int);
extern "C" int __stdcall SetConsoleOutputCP(unsigned int);
#endif
using namespace std;

// Лаб_4. Обратная польская запись (вариант 5 из Таблицы 1)
// Выражение: a*(b-c+d)/e
// Тест: a=9.7, b=8.2, c=3.6, d=4.1, e=0.5 -> ожидается 168.78

struct CharNode { char ch; CharNode* next; };
struct DoubleNode { double val; DoubleNode* next; };

void pushC(CharNode*& t, char c) { t = new CharNode{c, t}; }
char popC(CharNode*& t) { char c = t->ch; CharNode* p = t; t = t->next; delete p; return c; }
void pushD(DoubleNode*& t, double v) { t = new DoubleNode{v, t}; }
double popD(DoubleNode*& t) { double v = t->val; DoubleNode* p = t; t = t->next; delete p; return v; }

int prio(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

string toRPN(const string& infix) {
    CharNode* st = nullptr;
    string out;
    for (char c : infix) {
        if (isspace((unsigned char)c)) continue;
        if (isalpha((unsigned char)c)) out += c;
        else if (c == '(') pushC(st, c);
        else if (c == ')') {
            while (st && st->ch != '(') out += popC(st);
            if (st) popC(st);
        } else {
            while (st && prio(st->ch) >= prio(c)) out += popC(st);
            pushC(st, c);
        }
    }
    while (st) out += popC(st);
    return out;
}

double evalRPN(const string& rpn, const double vals[5]) {
    DoubleNode* st = nullptr;
    for (char c : rpn) {
        if (c >= 'a' && c <= 'e') pushD(st, vals[c - 'a']);
        else {
            double b = popD(st), a = popD(st);
            if (c == '+') pushD(st, a + b);
            else if (c == '-') pushD(st, a - b);
            else if (c == '*') pushD(st, a * b);
            else if (c == '/') pushD(st, a / b);
        }
    }
    return st ? popD(st) : 0.0;
}

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    string expr = "a*(b-c+d)/e";
    double vals[5] = {9.7, 8.2, 3.6, 4.1, 0.5};
    string rpn = toRPN(expr);
    cout << "Инфиксная: " << expr << "\n";
    cout << "ОПЗ:       " << rpn << "\n";
    cout << "Результат: " << fixed << setprecision(2) << evalRPN(rpn, vals) << "\n";
    return 0;
}
