#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#ifdef _WIN32
extern "C" int __stdcall SetConsoleCP(unsigned int);
extern "C" int __stdcall SetConsoleOutputCP(unsigned int);
#endif
using namespace std;

// АиП, Лабораторная 6 (Указатели.pdf, вариант 5)
// Отсортировать отрицательные элементы каждого столбца матрицы по возрастанию,
// положительные оставить на своих местах. Динамическая память как одномерный массив.

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif
    srand((unsigned)time(nullptr));

    int rows = 5, cols = 4;
    int* m = new int[rows * cols];

    cout << "Исходная матрица:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            *(m + i * cols + j) = rand() % 41 - 20; // -20..20
            cout << setw(5) << *(m + i * cols + j);
        }
        cout << "\n";
    }

    // Сортировка обменом только среди отрицательных элементов в каждом столбце
    for (int j = 0; j < cols; j++) {
        for (int i = 0; i < rows - 1; i++) {
            if (*(m + i * cols + j) >= 0) continue;
            for (int k = i + 1; k < rows; k++) {
                if (*(m + k * cols + j) < 0 &&
                    *(m + k * cols + j) < *(m + i * cols + j)) {
                    int tmp = *(m + i * cols + j);
                    *(m + i * cols + j) = *(m + k * cols + j);
                    *(m + k * cols + j) = tmp;
                }
            }
        }
    }

    cout << "\nПосле сортировки отрицательных в столбцах:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) cout << setw(5) << *(m + i * cols + j);
        cout << "\n";
    }

    delete[] m;
    return 0;
}
