#ifndef RATIONAL_H
#define RATIONAL_H

#include "Integer.h"

// Класс для рациональных чисел (дробей)
class Rational {
private:
    Integer numerator;   // числитель (может быть отрицательным)
    Integer denominator; // знаменатель (всегда положительный)

    void normalize(); // сокращение дроби (приватный метод)

public:
    // Конструкторы
    Rational();                                    // 0/1
    Rational(const Integer& num, const Integer& den);
    Rational(int num);                             // из int
    Rational(double d);                            // из double (приближённо)

    // Доступ к полям
    Integer getNumerator() const { return numerator; }
    Integer getDenominator() const { return denominator; }
    void setNumerator(const Integer& num);
    void setDenominator(const Integer& den);

    // Свойства
    bool isProper() const;      // правильная дробь (|числитель| < знаменатель)
    bool isImproper() const;    // неправильная
    bool isPositive() const;
    bool isNegative() const;
    bool isSameObject(const Rational& other) const { return this == &other; }

    // Методы получения значений
    Rational reciprocal() const;       // обратная дробь
    Rational simplified() const;       // упрощённая копия
    Integer integerPart() const;       // целая часть
    Rational fractionalPart() const;   // дробная часть

    // Модификация
    void simplify();   // упрощает текущую дробь
    void invert();     // замена на обратную

    // Операторы
    Rational operator-() const;
    Rational operator+() const { return *this; }
    Rational operator+(const Rational& other) const;
    Rational operator-(const Rational& other) const;
    Rational operator*(const Rational& other) const;
    Rational operator/(const Rational& other) const;
    Rational& operator+=(const Rational& other);
    Rational& operator-=(const Rational& other);
    Rational& operator*=(const Rational& other);
    Rational& operator/=(const Rational& other);

    bool operator==(const Rational& other) const;
    bool operator!=(const Rational& other) const;
    bool operator<(const Rational& other) const;
    bool operator<=(const Rational& other) const;
    bool operator>(const Rational& other) const;
    bool operator>=(const Rational& other) const;

    std::string toString() const;
};

#endif