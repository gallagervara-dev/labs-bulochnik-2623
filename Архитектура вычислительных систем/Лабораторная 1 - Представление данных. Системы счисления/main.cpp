#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>
#ifdef _WIN32
extern "C" int __stdcall SetConsoleCP(unsigned int);
extern "C" int __stdcall SetConsoleOutputCP(unsigned int);
#endif
using namespace std;

// АВС, Лабораторная 1 (вариант 5: основание 5 + 3 = 8, нечётный вариант -> из 8-ричной в 2-ичную)

int charToDigit(char c, int base) {
    c = (char)toupper((unsigned char)c);
    int v = -1;
    if (c >= '0' && c <= '9') v = c - '0';
    else if (c >= 'A' && c <= 'Z') v = 10 + (c - 'A');
    return (v >= 0 && v < base) ? v : -1;
}

char digitToChar(int d) {
    return (d < 10) ? (char)('0' + d) : (char)('A' + (d - 10));
}

bool toDecimal(const string& s, int base, long long& out) {
    if (s.empty() || base < 2 || base > 36) return false;
    bool neg = false;
    size_t i = 0;
    if (s[0] == '-') { neg = true; i = 1; }
    if (i >= s.size()) return false;
    long long res = 0;
    for (; i < s.size(); i++) {
        int d = charToDigit(s[i], base);
        if (d < 0) return false;
        res = res * base + d;
    }
    out = neg ? -res : res;
    return true;
}

string fromDecimal(long long val, int base) {
    if (val == 0) return "0";
    bool neg = val < 0;
    unsigned long long u = neg ? (unsigned long long)(-val) : (unsigned long long)val;
    string out;
    while (u > 0) {
        out.push_back(digitToChar((int)(u % base)));
        u /= base;
    }
    if (neg) out.push_back('-');
    reverse(out.begin(), out.end());
    return out;
}

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    string sBase, sNum;

    cout << "=== Задание 1: перевод в 10-чную систему (вар. 5 -> основание 8) ===\n";
    cout << "Введите основание: "; cin >> sBase;
    cout << "Введите число: "; cin >> sNum;
    long long b1 = 0, v1 = 0;
    if (toDecimal(sBase, 10, b1) && toDecimal(sNum, (int)b1, v1))
        cout << "В 10-чной: " << v1 << "\n\n";
    else
        cout << "Ошибка: некорректное число или основание!\n\n";

    cout << "=== Задание 2: перевод из 10-чной системы ===\n";
    cout << "Введите 10-чное число: "; cin >> sNum;
    cout << "Введите основание (для вар. 5 = 8): "; cin >> sBase;
    long long d2 = 0, b2 = 0;
    if (toDecimal(sNum, 10, d2) && toDecimal(sBase, 10, b2) && b2 >= 2 && b2 <= 36)
        cout << "В системе " << b2 << ": " << fromDecimal(d2, (int)b2) << "\n\n";
    else
        cout << "Ошибка ввода!\n\n";

    cout << "=== Задание 3.1: 2 -> 16 и 2 ===\n";
    cout << "Введите двоичное число: "; cin >> sNum;
    long long binV = 0;
    if (toDecimal(sNum, 2, binV)) {
        cout << "16-ричное: " << fromDecimal(binV, 16) << "\n";
        cout << "2-ичное:   " << fromDecimal(binV, 2) << "\n\n";
    } else cout << "Ошибка: только 0 и 1!\n\n";

    cout << "=== Задание 3.2 (нечётный вариант 5): 8 -> 2 ===\n";
    cout << "Введите 8-ричное число (цифры 0..7): "; cin >> sNum;
    long long octV = 0;
    if (toDecimal(sNum, 8, octV))
        cout << "2-ичное: " << fromDecimal(octV, 2) << "\n\n";
    else
        cout << "Ошибка: допустимы только цифры 0..7!\n\n";

    cout << "=== Задания 4.1 и 4.2: арифметика в системе (вар. 5 -> 8) ===\n";
    int base = 8;
    string sa, sb;
    cout << "Введите основание (для вар. 5 = 8): "; cin >> base;
    cout << "Введите A и B: "; cin >> sa >> sb;
    long long a = 0, b = 0;
    if (!toDecimal(sa, base, a) || !toDecimal(sb, base, b)) {
        cout << "Ошибка: цифры не соответствуют алфавиту системы " << base << "!\n";
        return 1;
    }
    cout << "A + B = " << fromDecimal(a + b, base) << "\n";
    cout << "A - B = " << fromDecimal(a - b, base) << "\n";
    cout << "A * B = " << fromDecimal(a * b, base) << "\n";
    if (b != 0)
        cout << "A / B = " << fromDecimal(a / b, base) << " (ост. " << fromDecimal(a % b, base) << ")\n";
    else
        cout << "Деление на ноль невозможно!\n";
    return 0;
}
