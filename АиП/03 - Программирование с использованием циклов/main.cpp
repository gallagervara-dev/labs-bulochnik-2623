#include <iostream>
#ifdef _WIN32
extern "C" int __stdcall SetConsoleCP(unsigned int);
extern "C" int __stdcall SetConsoleOutputCP(unsigned int);
#endif
using namespace std;

// АиП, Лабораторная 3. Циклы (вариант 5)

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    // --- Задание 1.5: произведение целых чисел от A до B (for) ---
    int A, B;
    cout << "Задание 1. Введите A и B (A < B): ";
    cin >> A >> B;
    long long prod = 1;
    for (int i = A; i <= B; i++) {
        prod *= i;
    }
    cout << "Произведение чисел от " << A << " до " << B << " = " << prod << "\n\n";

    // --- Задание 2.5: сумма отрицательных чисел до первого 0 (while) ---
    cout << "Задание 2. Вводите числа (окончание - 0): ";
    int x, negSum = 0;
    while (cin >> x && x != 0) {
        if (x < 0) negSum += x;
    }
    cout << "Сумма отрицательных = " << negSum << "\n\n";

    // --- Задание 3.5: все четырехзначные числа с различными цифрами ---
    int count = 0;
    cout << "Задание 3. Первые 10 четырехзначных чисел с разными цифрами: ";
    for (int n = 1000; n <= 9999; n++) {
        int d1 = n / 1000;
        int d2 = (n / 100) % 10;
        int d3 = (n / 10) % 10;
        int d4 = n % 10;
        if (d1 != d2 && d1 != d3 && d1 != d4 &&
            d2 != d3 && d2 != d4 && d3 != d4) {
            if (count < 10) cout << n << " ";
            count++;
        }
    }
    cout << "\nВсего таких чисел: " << count << "\n";

    return 0;
}
