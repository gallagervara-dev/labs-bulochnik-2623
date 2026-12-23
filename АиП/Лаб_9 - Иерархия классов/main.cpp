#include <iostream>
#include <iomanip>
#include <cmath>
#ifdef _WIN32
extern "C" int __stdcall SetConsoleCP(unsigned int);
extern "C" int __stdcall SetConsoleOutputCP(unsigned int);
#endif
using namespace std;

// Лаб_9. Иерархия классов на основе абстрактного базового класса (вариант 5):
// Trapezium_Prisma — прямая призма, в основании равнобедренная трапеция.

class GeometricObject {
public:
    virtual ~GeometricObject() = default;
    virtual double baseArea() const = 0;
    virtual double sideArea() const = 0;
    virtual double totalArea() const = 0;
    virtual double volume() const = 0;
    virtual double weight() const = 0;
    virtual void print() const = 0;
};

class Trapezium_Prisma : public GeometricObject {
private:
    double a, b;    // параллельные стороны трапеции
    double h;       // высота трапеции-основания
    double H;       // высота призмы
    double density; // плотность металла (например, сталь = 7.8 г/см^3)

public:
    Trapezium_Prisma(double a_, double b_, double h_, double H_, double dens = 7.8)
        : a(a_), b(b_), h(h_), H(H_), density(dens) {}

    // S_осн = (a + b) * h / 2
    double baseArea() const override {
        return (a + b) * h / 2.0;
    }

    // S_бок = (a + b + 2 * sqrt((a - b)^2 / 4 + h^2)) * H
    double sideArea() const override {
        double leg = sqrt(0.25 * (a - b) * (a - b) + h * h);
        return (a + b + 2.0 * leg) * H;
    }

    // S_полн = 2 * S_осн + S_бок
    double totalArea() const override {
        return 2.0 * baseArea() + sideArea();
    }

    double volume() const override {
        return baseArea() * H;
    }

    double weight() const override {
        return volume() * density;
    }

    void print() const override {
        cout << fixed << setprecision(3);
        cout << "Прямая трапециевидная призма (a=" << a << ", b=" << b
             << ", h=" << h << ", H=" << H << ", плотность=" << density << "):\n";
        cout << "  S_осн  = " << baseArea() << "\n";
        cout << "  S_бок  = " << sideArea() << "\n";
        cout << "  S_полн = " << totalArea() << "\n";
        cout << "  Объём  = " << volume() << "\n";
        cout << "  Вес    = " << weight() << "\n";
    }
};

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    Trapezium_Prisma p(10.0, 6.0, 3.0, 8.0, 7.8);
    GeometricObject* obj = &p;
    obj->print();
    return 0;
}
