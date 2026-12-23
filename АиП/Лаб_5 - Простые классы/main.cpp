#include <iostream>
#include <iomanip>
#ifdef _WIN32
extern "C" int __stdcall SetConsoleCP(unsigned int);
extern "C" int __stdcall SetConsoleOutputCP(unsigned int);
#endif
using namespace std;

// Лаб_5. Простые классы (вариант 5): класс Fraction
// Поля: целая часть (long long со знаком) и дробная часть (unsigned int, 2 знака = сотые доли).

class Fraction {
private:
    long long whole;     // целая часть со знаком
    unsigned int frac;   // дробная часть (0..99, т.е. сотые доли)

    long long toHundredths() const {
        long long sign = (whole < 0) ? -1 : 1;
        return whole * 100 + sign * (long long)frac;
    }

    void fromHundredths(long long h) {
        whole = h / 100;
        long long r = h % 100;
        frac = (unsigned int)(r < 0 ? -r : r);
    }

public:
    void init(long long w, unsigned int f) {
        whole = w;
        frac = f % 100;
    }

    void read() {
        cout << "Введите целую и дробную (0..99) части: ";
        cin >> whole >> frac;
        frac %= 100;
    }

    void display() const {
        cout << whole << "." << setw(2) << setfill('0') << frac << setfill(' ');
    }

    Fraction add(const Fraction& o) const { Fraction r; r.fromHundredths(toHundredths() + o.toHundredths()); return r; }
    Fraction sub(const Fraction& o) const { Fraction r; r.fromHundredths(toHundredths() - o.toHundredths()); return r; }
    Fraction mul(const Fraction& o) const { Fraction r; r.fromHundredths((toHundredths() * o.toHundredths()) / 100); return r; }
    bool equal(const Fraction& o) const { return toHundredths() == o.toHundredths(); }
};

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    Fraction a, b;
    a.init(3, 50); // 3.50
    b.init(1, 75); // 1.75
    cout << "a = "; a.display(); cout << "\n";
    cout << "b = "; b.display(); cout << "\n";
    cout << "a + b = "; a.add(b).display(); cout << "\n";
    cout << "a - b = "; a.sub(b).display(); cout << "\n";
    cout << "a * b = "; a.mul(b).display(); cout << "\n";
    cout << "a == b: " << a.equal(b) << "\n";
    return 0;
}
