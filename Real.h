#ifndef REAL_H
#define REAL_H

#include "Integer.h"
#include "Rational.h"

// Класс для действительных чисел (целая + дробная часть)
class Real {
private:
    Integer intPart;   // целая часть
    Rational fracPart; // дробная часть (0 <= fracPart < 1)

public:
    // Конструкторы
    Real();                                    // 0
    Real(const Integer& integer, const Rational& fraction);
    Real(int value);
    Real(double value);

    Integer getIntegerPart() const { return intPart; }
    Rational getFractionalPart() const { return fracPart; }
    void setIntegerPart(const Integer& i) { intPart = i; }
    void setFractionalPart(const Rational& f); // проверяет, что дробная часть < 1

    bool isDecimal() const;   // имеет ли дробную часть > 0
    bool isPositive() const;
    bool isNegative() const;
    bool isSameObject(const Real& other) const { return this == &other; }

    Real operator-() const;
    Real operator+() const { return *this; }
    Real operator+(const Real& other) const;
    Real operator-(const Real& other) const;
    Real operator*(const Real& other) const;
    Real operator/(const Real& other) const;
    Real& operator+=(const Real& other);
    Real& operator-=(const Real& other);
    Real& operator*=(const Real& other);
    Real& operator/=(const Real& other);

    bool operator==(const Real& other) const;
    bool operator!=(const Real& other) const;
    bool operator<(const Real& other) const;
    bool operator<=(const Real& other) const;
    bool operator>(const Real& other) const;
    bool operator>=(const Real& other) const;

    std::string toString() const;

private:
    bool isZero() const; // вспомогательный метод для проверки на ноль
};

#endif