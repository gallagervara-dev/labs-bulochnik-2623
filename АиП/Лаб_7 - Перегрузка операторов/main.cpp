#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#ifdef _WIN32
extern "C" int __stdcall SetConsoleCP(unsigned int);
extern "C" int __stdcall SetConsoleOutputCP(unsigned int);
#endif
using namespace std;

// Лаб_7. Перегрузка операторов (вариант 5):
// структура Pair + класс Fraction, все операции реализованы как дружественные функции.

struct Pair {
    long long first;
    unsigned int second;
    Pair(long long f = 0, unsigned int s = 0) : first(f), second(s) {}
};

class Fraction {
private:
    Pair p; // first — целая часть, second — дробная (сотые доли 0..99)

    long long toH() const {
        long long sign = (p.first < 0) ? -1 : 1;
        return p.first * 100 + sign * (long long)p.second;
    }

    static Fraction fromH(long long h) {
        long long w = h / 100;
        long long r = h % 100;
        return Fraction(w, (unsigned int)(r < 0 ? -r : r));
    }

public:
    Fraction(long long w = 0, unsigned int f = 0) : p(w, f % 100) {}
    Fraction(const Pair& pr) : p(pr.first, pr.second % 100) {}

    string toString() const {
        ostringstream os;
        os << p.first << "." << setw(2) << setfill('0') << p.second;
        return os.str();
    }

    friend Fraction operator+(const Fraction& a, const Fraction& b) {
        return fromH(a.toH() + b.toH());
    }
    friend Fraction operator-(const Fraction& a, const Fraction& b) {
        return fromH(a.toH() - b.toH());
    }
    friend Fraction operator*(const Fraction& a, const Fraction& b) {
        return fromH((a.toH() * b.toH()) / 100);
    }
    friend bool operator==(const Fraction& a, const Fraction& b) {
        return a.toH() == b.toH();
    }
    friend ostream& operator<<(ostream& os, const Fraction& f) {
        os << f.toString();
        return os;
    }
};

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    Fraction a(Pair(2, 50)); // 2.50
    Fraction b(1, 25);       // 1.25

    cout << "a = " << a << ", b = " << b << "\n";
    cout << "a + b = " << (a + b) << "\n";
    cout << "a - b = " << (a - b) << "\n";
    cout << "a * b = " << (a * b) << "\n";
    cout << "a == b: " << (a == b) << "\n";
    return 0;
}
