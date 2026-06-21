#include "Rational.h"
#include <cmath>
#include <stdexcept>

Rational::Rational() : numerator(0), denominator(1) {}

Rational::Rational(const Integer& num, const Integer& den) : numerator(num), denominator(den) {
    if (den.isZero()) throw std::runtime_error("Знаменатель не может быть нулём!");
    if (den.isNegative()) {
        numerator = -numerator;
        denominator = -denominator;
    }
    normalize();
}

Rational::Rational(int num) : numerator(num), denominator(1) {}

Rational::Rational(double d) {
    // Преобразуем double в дробь с точностью 1e-6
    const long long precision = 1000000;
    long long num = static_cast<long long>(std::round(d * precision));
    *this = Rational(Integer(true, num), Integer(true, precision));
}

void Rational::normalize() {
    if (numerator.isZero()) {
        denominator = Integer(true, 1);
        return;
    }
    Integer g = Integer::gcd(numerator, denominator);
    numerator = numerator / g;
    denominator = denominator / g;
    if (denominator.isNegative()) {
        numerator = -numerator;
        denominator = -denominator;
    }
}

void Rational::setNumerator(const Integer& num) {
    numerator = num;
    normalize();
}
void Rational::setDenominator(const Integer& den) {
    if (den.isZero()) throw std::runtime_error("Знаменатель не может быть нулём!");
    denominator = den;
    if (denominator.isNegative()) {
        numerator = -numerator;
        denominator = -denominator;
    }
    normalize();
}

bool Rational::isProper() const {
    // Сравниваем |числитель| и знаменатель
    return numerator.getValue() < denominator.getValue();
}
bool Rational::isImproper() const {
    return !isProper();
}
bool Rational::isPositive() const {
    return numerator.isPositive() && denominator.isPositive();
}
bool Rational::isNegative() const {
    return numerator.isNegative();
}

Rational Rational::reciprocal() const {
    if (numerator.isZero()) throw std::runtime_error("Ноль не имеет обратной дроби");
    return Rational(denominator, numerator);
}

Rational Rational::simplified() const {
    Rational copy = *this;
    copy.normalize();
    return copy;
}

Integer Rational::integerPart() const {
    return numerator / denominator;
}

Rational Rational::fractionalPart() const {
    Integer rem = numerator % denominator;
    return Rational(rem, denominator);
}

void Rational::simplify() { normalize(); }
void Rational::invert() {
    if (numerator.isZero()) throw std::runtime_error("Ноль нельзя инвертировать");
    std::swap(numerator, denominator);
    if (denominator.isNegative()) {
        numerator = -numerator;
        denominator = -denominator;
    }
}

Rational Rational::operator-() const {
    return Rational(-numerator, denominator);
}

Rational Rational::operator+(const Rational& other) const {
    Integer num = numerator * other.denominator + other.numerator * denominator;
    Integer den = denominator * other.denominator;
    return Rational(num, den);
}

Rational Rational::operator-(const Rational& other) const {
    return *this + (-other);
}

Rational Rational::operator*(const Rational& other) const {
    Integer num = numerator * other.numerator;
    Integer den = denominator * other.denominator;
    return Rational(num, den);
}

Rational Rational::operator/(const Rational& other) const {
    if (other.numerator.isZero()) throw std::runtime_error("Деление на ноль");
    return *this * other.reciprocal();
}

Rational& Rational::operator+=(const Rational& other) { *this = *this + other; return *this; }
Rational& Rational::operator-=(const Rational& other) { *this = *this - other; return *this; }
Rational& Rational::operator*=(const Rational& other) { *this = *this * other; return *this; }
Rational& Rational::operator/=(const Rational& other) { *this = *this / other; return *this; }

bool Rational::operator==(const Rational& other) const {
    return numerator == other.numerator && denominator == other.denominator;
}
bool Rational::operator!=(const Rational& other) const { return !(*this == other); }
bool Rational::operator<(const Rational& other) const {
    return (numerator * other.denominator) < (other.numerator * denominator);
}
bool Rational::operator<=(const Rational& other) const { return *this < other || *this == other; }
bool Rational::operator>(const Rational& other) const { return !(*this <= other); }
bool Rational::operator>=(const Rational& other) const { return !(*this < other); }

std::string Rational::toString() const {
    return numerator.toString() + "/" + denominator.toString();
}