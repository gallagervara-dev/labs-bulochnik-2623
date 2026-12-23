#include <iostream>
#include <string>
#ifdef _WIN32
extern "C" int __stdcall SetConsoleCP(unsigned int);
extern "C" int __stdcall SetConsoleOutputCP(unsigned int);
#endif
using namespace std;

// АиП, Лабораторная 7. Структуры (вариант 5)
// Подсчитать, сколько студентов имеют неудовлетворительную оценку (< 3) по заданному предмету.

const int SUBJ_COUNT = 4;

struct Subject {
    string name;
    int grade;
};

struct Student {
    string fio;
    Subject subjects[SUBJ_COUNT];
};

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    int n = 5;
    Student* group = new Student[n]{
        {"Булочник И. А.", {{"АиП", 5}, {"ПИ", 5}, {"АВС", 4}, {"Математика", 5}}},
        {"Иванов А. П.",   {{"АиП", 2}, {"ПИ", 3}, {"АВС", 4}, {"Математика", 4}}},
        {"Петрова М. С.",  {{"АиП", 4}, {"ПИ", 4}, {"АВС", 5}, {"Математика", 4}}},
        {"Сидоров Д. И.",  {{"АиП", 2}, {"ПИ", 4}, {"АВС", 3}, {"Математика", 2}}},
        {"Козлов К. В.",   {{"АиП", 4}, {"ПИ", 4}, {"АВС", 4}, {"Математика", 4}}}
    };

    string target;
    cout << "Введите название предмета (АиП / ПИ / АВС / Математика): ";
    cin >> target;

    int badCount = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < SUBJ_COUNT; j++) {
            if (group[i].subjects[j].name == target && group[i].subjects[j].grade < 3) {
                cout << "Неуд: " << group[i].fio << " (" << group[i].subjects[j].grade << ")\n";
                badCount++;
            }
        }
    }

    cout << "Количество студентов с неудом по предмету «" << target << "»: " << badCount << "\n";

    delete[] group;
    return 0;
}
