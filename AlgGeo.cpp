#include <iostream>
#include "Integer.h"
#include "Rational.h"
#include "Real.h"
#include "Point2d.h"
#include "Segment.h"
#include <windows.h>

using namespace std;

int main() {

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "=== Проверка Integer ===\n";
    Integer a(5), b(3), c(-7);
    cout << "a=" << a.toString() << " b=" << b.toString() << " c=" << c.toString() << endl;
    cout << "a+b=" << (a + b).toString() << endl;
    cout << "НОД(5,3)=" << Integer::gcd(a, b).toString() << endl;
    cout << "НОК(5,3)=" << Integer::lcm(a, b).toString() << endl;
    cout << "5 простое? " << (a.isPrime() ? "да" : "нет") << endl;
    cout << "c отрицательное? " << (c.isNegative() ? "да" : "нет") << endl;

    cout << "\n=== Проверка Rational ===\n";
    Rational r1(3, 4), r2(2, 5);
    cout << "r1=" << r1.toString() << ", r2=" << r2.toString() << endl;
    cout << "r1+r2=" << (r1 + r2).toString() << endl;
    cout << "r1 * r2=" << (r1 * r2).toString() << endl;
    cout << "целая часть r1=" << r1.integerPart().toString() << endl;
    cout << "дробная часть r1=" << r1.fractionalPart().toString() << endl;

    cout << "\n=== Проверка Real ===\n";
    Real re1(3.14), re2(2.71);
    cout << "re1=" << re1.toString() << ", re2=" << re2.toString() << endl;
    cout << "re1+re2=" << (re1 + re2).toString() << endl;

    cout << "\n=== Проверка Point2d и Segment ===\n";
    Point2d p1(Real(0), Real(0)), p2(Real(3), Real(4));
    cout << "p1 = (" << p1.getX().toString() << "," << p1.getY().toString() << ")" << endl;
    cout << "p2 = (" << p2.getX().toString() << "," << p2.getY().toString() << ")" << endl;
    cout << "расстояние = " << p1.distanceTo(p2).toString() << endl;

    Segment seg1(p1, p2);
    Point2d p3(Real(1), Real(1)), p4(Real(2), Real(2));
    Segment seg2(p3, p4);
    cout << "длина seg1 = " << seg1.length().toString() << endl;
    cout << "seg1 и seg2 пересекаются? " << (seg1.intersects(seg2) ? "да" : "нет") << endl;

    return 0;
}