#include <iostream>
#include <cmath>
#ifdef _WIN32
extern "C" int __stdcall SetConsoleCP(unsigned int);
extern "C" int __stdcall SetConsoleOutputCP(unsigned int);
#endif
using namespace std;

// АиП, Лабораторная 1. Линейные алгоритмы (вариант 5)
// Строго без if, switch, for и while.

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    // --- Задание 1.5: энергия материальной точки W = (2*pi*x^2 + A*x^2*m) / T^2 ---
    const double PI = 3.14159265;
    const double T = 2.0;    // период колебания
    const double m = 0.2;    // масса
    double A, x;
    cout << "Задание 1. Введите амплитуду A и координату x: ";
    cin >> A >> x;
    double W = (2.0 * PI * x * x + A * x * x * m) / (T * T);
    cout << "Энергия W = " << W << "\n\n";

    // --- Задание 2.5: условие, что оба числа A и B нечетные ---
    int n1, n2;
    cout << "Задание 2. Введите два целых числа A и B: ";
    cin >> n1 >> n2;
    bool bothOdd = (n1 % 2 != 0) && (n2 % 2 != 0);
    cout << "Оба числа нечетные (1-да, 0-нет): " << bothOdd << "\n\n";

    // --- Задание 3.5: среднее геометрическое sqrt(a * b) ---
    double a, b;
    cout << "Задание 3. Введите два неотрицательных числа a и b: ";
    cin >> a >> b;
    double geom = sqrt(a * b);
    cout << "Среднее геометрическое = " << geom << "\n\n";

    // --- Задание 4.5: трехзначное число наоборот ---
    int num;
    cout << "Задание 4. Введите трехзначное число: ";
    cin >> num;
    int d1 = num / 100;         // сотни
    int d2 = (num / 10) % 10;   // десятки
    int d3 = num % 10;          // единицы
    int rev = d3 * 100 + d2 * 10 + d1;
    cout << "Число справа налево: " << rev << "\n\n";

    // --- Задание 5.5: число B находится между A и C ---
    int pA, pB, pC;
    cout << "Задание 5. Введите три целых числа A, B, C: ";
    cin >> pA >> pB >> pC;
    bool between = (pA < pB && pB < pC) || (pC < pB && pB < pA);
    cout << "B между A и C (1-да, 0-нет): " << between << "\n";

    return 0;
}
