#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <cstdio>
#ifdef _WIN32
extern "C" int __stdcall SetConsoleCP(unsigned int);
extern "C" int __stdcall SetConsoleOutputCP(unsigned int);
#endif
using namespace std;

// Лаб_6. Классы, конструкторы (вариант 5): класс Time («час:минута:секунда»)

class Time {
private:
    int h, m, s;

    void normalize(int totalSec) {
        totalSec = ((totalSec % 86400) + 86400) % 86400; // в пределах суток
        h = totalSec / 3600;
        m = (totalSec % 3600) / 60;
        s = totalSec % 60;
    }

public:
    // 1. Конструктор числами (минуты и секунды по умолчанию = 0)
    Time(int hh = 0, int mm = 0, int ss = 0) {
        normalize(hh * 3600 + mm * 60 + ss);
    }

    // 2. Конструктор из строки вида "23:59:59"
    Time(const string& str) {
        int hh = 0, mm = 0, ss = 0;
        sscanf(str.c_str(), "%d:%d:%d", &hh, &mm, &ss);
        normalize(hh * 3600 + mm * 60 + ss);
    }

    // 3. Конструктор из общего числа секунд
    explicit Time(long totalSec) {
        normalize((int)totalSec);
    }

    int toSeconds() const { return h * 3600 + m * 60 + s; }

    int diffSeconds(const Time& o) const {
        return toSeconds() - o.toSeconds();
    }

    Time addSeconds(int sec) const {
        return Time((long)(toSeconds() + sec));
    }

    Time subSeconds(int sec) const {
        return Time((long)(toSeconds() - sec));
    }

    bool equal(const Time& o) const { return toSeconds() == o.toSeconds(); }
    bool greater(const Time& o) const { return toSeconds() > o.toSeconds(); }

    string toString() const {
        ostringstream os;
        os << setw(2) << setfill('0') << h << ":"
           << setw(2) << setfill('0') << m << ":"
           << setw(2) << setfill('0') << s;
        return os.str();
    }

    void read() {
        cout << "Введите час минуту секунду: ";
        cin >> h >> m >> s;
        normalize(h * 3600 + m * 60 + s);
    }

    void display() const { cout << toString(); }
};

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    Time t1(14, 30);             // числами (секунды по умолчанию 0)
    Time t2("23:59:50");         // строкой
    Time t3(3665L);              // секундами (01:01:05)

    cout << "t1 = " << t1.toString() << "\n";
    cout << "t2 = " << t2.toString() << "\n";
    cout << "t3 = " << t3.toString() << "\n";
    cout << "t2 + 20 сек = " << t2.addSeconds(20).toString() << "\n";
    cout << "t1 - 120 сек = " << t1.subSeconds(120).toString() << "\n";
    cout << "Разница t2 - t1 = " << t2.diffSeconds(t1) << " сек.\n";
    return 0;
}
