#include <iostream>
#include <iomanip>
#include <cmath>
#ifdef _WIN32
extern "C" int __stdcall SetConsoleCP(unsigned int);
extern "C" int __stdcall SetConsoleOutputCP(unsigned int);
#endif
using namespace std;

// Лаб_8. Наследование классов и динамический полиморфизм (вариант 5):
// Базовый класс «Круг» (Circle), производный «Шар» (Sphere).

const double PI = 3.14159265;

class Circle {
protected:
    double r; // радиус

public:
    Circle(double radius) : r(radius) {}
    virtual ~Circle() = default;

    // Площадь круга: pi * r^2
    virtual double calc() const {
        return PI * r * r;
    }

    virtual void print() const {
        cout << fixed << setprecision(3);
        cout << "Круг: радиус = " << r << ", площадь = " << calc();
    }
};

class Sphere : public Circle {
public:
    Sphere(double radius) : Circle(radius) {}

    // Объём шара: (4/3) * pi * r^3 (использует площадь круга из базового класса)
    double calc() const override {
        return (4.0 / 3.0) * Circle::calc() * r;
    }

    void print() const override {
        cout << fixed << setprecision(3);
        cout << "Шар:  радиус = " << r << ", объём = " << calc();
    }
};

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    Circle c(3.0);
    Sphere s(3.0);

    cout << "Прямой вызов:\n";
    c.print(); cout << "\n";
    s.print(); cout << "\n\n";

    cout << "Динамический полиморфизм (через Circle*):\n";
    Circle* arr[2] = { &c, &s };
    for (int i = 0; i < 2; i++) {
        arr[i]->print();
        cout << "\n";
    }
    return 0;
}
