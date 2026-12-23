#include <iostream>
#ifdef _WIN32
extern "C" int __stdcall SetConsoleCP(unsigned int);
extern "C" int __stdcall SetConsoleOutputCP(unsigned int);
#endif
using namespace std;

// АиП, Лабораторная 6 (Динамические массивы.pdf, вариант 5)
// Неубывающий массив {ai} и число x: найти индекс i такой, что a[i] <= x <= a[i+1].

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    int n;
    cout << "Введите размер неубывающего массива n: ";
    cin >> n;
    int* a = new int[n];
    cout << "Введите " << n << " чисел по неубыванию: ";
    for (int i = 0; i < n; i++) cin >> *(a + i);

    int x;
    cout << "Введите x: ";
    cin >> x;

    int found = -1;
    for (int i = 0; i < n - 1; i++) {
        if (*(a + i) <= x && x <= *(a + i + 1)) {
            found = i;
            break;
        }
    }

    if (found != -1) {
        cout << "Индекс i (с 1): " << (found + 1)
             << " (" << *(a + found) << " <= " << x << " <= " << *(a + found + 1) << ")\n";
    } else {
        cout << "Такого интервала нет.\n";
    }

    delete[] a;
    return 0;
}
