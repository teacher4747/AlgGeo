#include "Real.h"
#include <cmath>
#include <stdexcept>
#include <sstream>
#include <iomanip>

Real::Real() : intPart(0), fracPart(0, 1) {}

Real::Real(const Integer& integer, const Rational& fraction) : intPart(integer), fracPart(fraction) {
    // дробная часть должна быть в диапазоне [0, 1)
    if (fracPart.getNumerator() >= fracPart.getDenominator() || fracPart.isNegative())
        throw std::runtime_error("Дробная часть должна быть от 0 до 1 (не включая 1)");
}

Real::Real(int value) : intPart(value), fracPart(0, 1) {}

Real::Real(double value) {
    if (std::isnan(value) || std::isinf(value)) throw std::runtime_error("Некорректное double");
    double intPartDouble;
    double frac = std::modf(value, &intPartDouble);
    intPart = Integer(true, static_cast<long long>(intPartDouble));
    // преобразуем дробную часть в Rational с точностью 1e-6
    const long long precision = 1000000;
    long long fracScaled = static_cast<long long>(std::round(std::abs(frac) * precision));
    fracPart = Rational(Integer(true, fracScaled), Integer(true, precision));
    fracPart.simplify();
}

void Real::setFractionalPart(const Rational& f) {
    if (f.getNumerator() >= f.getDenominator() || f.isNegative())
        throw std::runtime_error("Дробная часть должна быть в [0,1)");
    fracPart = f;
}

bool Real::isDecimal() const {
    return !fracPart.getNumerator().isZero();
}

bool Real::isPositive() const {
    return intPart.isPositive() || (intPart.isZero() && fracPart.isPositive());
}
bool Real::isNegative() const {
    return intPart.isNegative() || (intPart.isZero() && fracPart.isNegative());
}

Real Real::operator-() const {
    if (isZero()) return *this;
    return Real(-intPart, fracPart);
}

// Сложение (аккуратно переносим целую часть из дробной)
Real Real::operator+(const Real& other) const {
    Integer intSum = intPart + other.intPart;
    Rational fracSum = fracPart + other.fracPart;
    // Если дробная часть >= 1, переносим в целую
    Integer carry = fracSum.getNumerator() / fracSum.getDenominator();
    Rational newFrac(fracSum.getNumerator() % fracSum.getDenominator(), fracSum.getDenominator());
    intSum = intSum + carry;
    return Real(intSum, newFrac);
}

Real Real::operator-(const Real& other) const {
    return *this + (-other);
}

// Умножение (приводим к double для простоты)
Real Real::operator*(const Real& other) const {
    double val1 = std::stod(toString());
    double val2 = std::stod(other.toString());
    return Real(val1 * val2);
}

Real Real::operator/(const Real& other) const {
    if (other.isZero()) throw std::runtime_error("Деление на ноль");
    double val1 = std::stod(toString());
    double val2 = std::stod(other.toString());
    return Real(val1 / val2);
}

Real& Real::operator+=(const Real& other) { *this = *this + other; return *this; }
Real& Real::operator-=(const Real& other) { *this = *this - other; return *this; }
Real& Real::operator*=(const Real& other) { *this = *this * other; return *this; }
Real& Real::operator/=(const Real& other) { *this = *this / other; return *this; }

bool Real::operator==(const Real& other) const {
    return intPart == other.intPart && fracPart == other.fracPart;
}
bool Real::operator!=(const Real& other) const { return !(*this == other); }
bool Real::operator<(const Real& other) const {
    if (intPart != other.intPart) return intPart < other.intPart;
    return fracPart < other.fracPart;
}
bool Real::operator<=(const Real& other) const { return *this < other || *this == other; }
bool Real::operator>(const Real& other) const { return !(*this <= other); }
bool Real::operator>=(const Real& other) const { return !(*this < other); }

bool Real::isZero() const {
    return intPart.isZero() && fracPart.getNumerator().isZero();
}

std::string Real::toString() const {
    std::string s = intPart.toString();
    if (!fracPart.getNumerator().isZero()) {
        s += ".";
        // Преобразуем дробную часть в десятичную строку с ограниченной точностью (6 знаков)
        long long num = fracPart.getNumerator().getValue();
        long long den = fracPart.getDenominator().getValue();
        // Вычисляем десятичные цифры, пока не получим точное представление или не достигнем лимита
        int maxDigits = 10; 
        for (int i = 0; i < maxDigits; ++i) {
            num *= 10;
            s += std::to_string(num / den);
            num %= den;
            if (num == 0) break;
        }
    }
    return s;
}
