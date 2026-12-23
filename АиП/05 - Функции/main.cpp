#include <iostream>
#include <cstdlib>
#ifdef _WIN32
extern "C" int __stdcall SetConsoleCP(unsigned int);
extern "C" int __stdcall SetConsoleOutputCP(unsigned int);
#endif
using namespace std;

// АиП, Лабораторная 5. Функции (вариант 5)
// Функция проверки простоты числа: делится без остатка только на 1 и на себя.

bool isPrime(int n) {
    if (n < 2) return false;
    for (int d = 2; d * d <= n; d++) {
        if (n % d == 0) return false;
    }
    return true;
}

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    int limit = 50;
    if (argc >= 2) {
        limit = atoi(argv[1]);
    } else {
        cout << "Введите верхнюю границу N: ";
        cin >> limit;
    }

    cout << "Простые числа от 2 до " << limit << ":\n";
    int cnt = 0;
    for (int i = 2; i <= limit; i++) {
        if (isPrime(i)) {
            cout << i << " ";
            cnt++;
        }
    }
    cout << "\nВсего простых чисел: " << cnt << "\n";
    return 0;
}
