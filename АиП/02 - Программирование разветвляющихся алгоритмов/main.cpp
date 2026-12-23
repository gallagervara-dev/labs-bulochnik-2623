#include <iostream>
#ifdef _WIN32
extern "C" int __stdcall SetConsoleCP(unsigned int);
extern "C" int __stdcall SetConsoleOutputCP(unsigned int);
#endif
using namespace std;

// АиП, Лабораторная 2. Разветвляющиеся алгоритмы (вариант 5)

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    // --- Задание 1.5: проверка таблицы умножения ---
    int x, y, ans;
    cout << "Задание 1. Введите два однозначных числа и их произведение: ";
    cin >> x >> y >> ans;
    if (ans == x * y) {
        cout << "Правильно!\n\n";
    } else {
        cout << "Неверно. Правильный ответ: " << (x * y) << "\n\n";
    }

    // --- Задание 2.5: "Мне k лет / год / года" ---
    int k;
    cout << "Задание 2. Введите возраст k: ";
    cin >> k;
    int last = k % 10;
    int last2 = k % 100;
    cout << "Мне " << k << " ";
    if (last2 >= 11 && last2 <= 14) cout << "лет\n\n";
    else if (last == 1) cout << "год\n\n";
    else if (last >= 2 && last <= 4) cout << "года\n\n";
    else cout << "лет\n\n";

    // --- Задание 3.5: склонение "копейка" (1..99) ---
    int kop;
    cout << "Задание 3. Введите число копеек (1..99): ";
    cin >> kop;
    cout << kop << " ";
    int kl = kop % 10;
    int kl2 = kop % 100;
    if (kl2 >= 11 && kl2 <= 14) cout << "копеек\n\n";
    else {
        switch (kl) {
            case 1: cout << "копейка\n\n"; break;
            case 2:
            case 3:
            case 4: cout << "копейки\n\n"; break;
            default: cout << "копеек\n\n"; break;
        }
    }

    // --- Задание 4.5: стоит ли поезд на платформе ---
    int a, b, c, d, n, m;
    cout << "Задание 4. Введите прибытие (a b), отправление (c d) и приход пассажира (n m): ";
    cin >> a >> b >> c >> d >> n >> m;
    // Переводим всё в минуты от начала суток для простого сравнения
    int arr = a * 60 + b;
    int dep = c * 60 + d;
    int pas = n * 60 + m;
    if (pas >= arr && pas <= dep) {
        cout << "Поезд стоит на платформе.\n";
    } else {
        cout << "Поезда нет на платформе.\n";
    }

    return 0;
}
