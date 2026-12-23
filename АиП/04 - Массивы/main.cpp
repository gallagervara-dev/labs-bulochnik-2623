#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <ctime>
#ifdef _WIN32
extern "C" int __stdcall SetConsoleCP(unsigned int);
extern "C" int __stdcall SetConsoleOutputCP(unsigned int);
#endif
using namespace std;

// АиП, Лабораторная 4. Массивы (вариант 5)

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif
    srand((unsigned)time(nullptr));

    // --- Доп. задача (Массивы.pdf, вар. 5): элементы, встречающиеся ровно 1 раз ---
    int k;
    cout << "Задача 0. Введите размер массива k: ";
    cin >> k;
    int a0[100];
    cout << "Введите " << k << " чисел: ";
    for (int i = 0; i < k; i++) cin >> a0[i];
    cout << "Встречаются ровно 1 раз: ";
    for (int i = 0; i < k; i++) {
        int cnt = 0;
        for (int j = 0; j < k; j++) if (a0[i] == a0[j]) cnt++;
        if (cnt == 1) cout << a0[i] << " ";
    }
    cout << "\n\n";

    // --- Задание 1.5: тип монотонности последовательности ---
    int n;
    cout << "Задание 1. Введите n: ";
    cin >> n;
    int a1[100];
    cout << "Введите " << n << " чисел: ";
    for (int i = 0; i < n; i++) cin >> a1[i];
    bool inc = true, dec = true, nonDec = true, nonInc = true;
    for (int i = 0; i < n - 1; i++) {
        if (a1[i] >= a1[i + 1]) inc = false;
        if (a1[i] <= a1[i + 1]) dec = false;
        if (a1[i] > a1[i + 1])  nonDec = false;
        if (a1[i] < a1[i + 1])  nonInc = false;
    }
    if (inc) cout << "Строго возрастающая\n\n";
    else if (dec) cout << "Строго убывающая\n\n";
    else if (nonDec) cout << "Неубывающая\n\n";
    else if (nonInc) cout << "Невозрастающая\n\n";
    else cout << "Не монотонная\n\n";

    // --- Задание 2.5: кол-во букв справа от единственной буквы 'н' в каждой строке ---
    string lines[3] = {"информатика", "программа", "консоль"};
    // для примера без кириллицы в char-индексах считаем по латинскому 'n'
    string lat[3] = {"info", "window", "line"};
    cout << "Задание 2. Букв справа от 'n':\n";
    for (int i = 0; i < 3; i++) {
        size_t pos = lat[i].find('n');
        int rightCnt = (pos != string::npos) ? (int)(lat[i].size() - pos - 1) : 0;
        cout << "  " << lat[i] << " -> " << rightCnt << "\n";
    }
    (void)lines;
    cout << "\n";

    // --- Задание 3.5: матрица A(a*b), удалить строку с первым мин. элементом на главной диагонали ---
    const int A = 4, B = 5;
    int mat[A][B];
    cout << "Задание 3. Исходная матрица " << A << "x" << B << ":\n";
    for (int i = 0; i < A; i++) {
        for (int j = 0; j < B; j++) {
            mat[i][j] = rand() % 50 + 10;
            cout << setw(4) << mat[i][j];
        }
        cout << "\n";
    }
    int minRow = 0;
    int lim = (A < B) ? A : B;
    for (int i = 1; i < lim; i++) {
        if (mat[i][i] < mat[minRow][minRow]) minRow = i;
    }
    cout << "Удаляем строку № " << (minRow + 1) << " (мин. на диагонали = " << mat[minRow][minRow] << ")\n";
    cout << "Новая матрица " << (A - 1) << "x" << B << ":\n";
    for (int i = 0; i < A; i++) {
        if (i == minRow) continue;
        for (int j = 0; j < B; j++) cout << setw(4) << mat[i][j];
        cout << "\n";
    }
    return 0;
}
