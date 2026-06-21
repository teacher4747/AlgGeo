#include "Integer.h"
#include <cmath>
#include <algorithm>
#include <stdexcept>

// Конструктор по умолчанию – число 0
Integer::Integer() : positive(true), value(0) {}

// Конструктор с явным знаком и модулем
Integer::Integer(bool pos, long long val) : positive(pos), value(val) {}

// Из int
Integer::Integer(int v) : positive(v >= 0), value(std::abs(static_cast<long long>(v))) {}

// Из double – берём целую часть
Integer::Integer(double v) : positive(v >= 0), value(static_cast<long long>(std::floor(std::abs(v)))) {}

// Из bool – true → 1, false → 0
Integer::Integer(bool v) : positive(true), value(v ? 1 : 0) {}

// Из строки
Integer::Integer(const std::string& str) {
    if (str.empty()) { positive = true; value = 0; return; }
    size_t i = 0;
    positive = true;
    if (str[0] == '-') { positive = false; i = 1; }
    else if (str[0] == '+') i = 1;
    value = 0;
    for (; i < str.size(); ++i) {
        if (!std::isdigit(str[i])) throw std::invalid_argument("Неверная строка для Integer");
        value = value * 10 + (str[i] - '0');
    }
}

bool Integer::isEven() const { return value % 2 == 0; }
bool Integer::isOdd() const { return value % 2 != 0; }
bool Integer::isNegative() const { return !positive && value != 0; }
bool Integer::isPositiveNumber() const { return positive && value != 0; }
bool Integer::isZero() const { return value == 0; }

bool Integer::isPrime() const {
    if (value <= 1) return false;
    if (value == 2) return true;
    if (value % 2 == 0) return false;
    for (long long i = 3; i * i <= value; i += 2)
        if (value % i == 0) return false;
    return true;
}

bool Integer::areCoprime(const Integer& a, const Integer& b) {
    return gcd(a, b).value == 1;
}

// Алгоритм Евклида для НОД
Integer Integer::gcd(const Integer& a, const Integer& b) {
    long long x = a.value, y = b.value;
    while (y != 0) {
        long long t = y;
        y = x % y;
        x = t;
    }
    return Integer(true, x);
}

Integer Integer::lcm(const Integer& a, const Integer& b) {
    if (a.value == 0 || b.value == 0) return Integer(true, 0);
    return Integer(true, (a.value / gcd(a, b).value) * b.value);
}

std::vector<Integer> Integer::primeDivisors(const Integer& n) {
    std::vector<Integer> res;
    long long num = n.value;
    for (long long i = 2; i * i <= num; ++i) {
        if (num % i == 0) {
            res.push_back(Integer(true, i));
            while (num % i == 0) num /= i;
        }
    }
    if (num > 1) res.push_back(Integer(true, num));
    return res;
}

// Унарный минус
Integer Integer::operator-() const {
    if (value == 0) return Integer(true, 0);
    return Integer(!positive, value);
}

// Сложение
Integer Integer::operator+(const Integer& other) const {
    if (positive == other.positive) {
        return Integer(positive, value + other.value);
    }
    else {
        // знаки разные – вычитаем меньшее по модулю из большего
        if (value >= other.value)
            return Integer(positive, value - other.value);
        else
            return Integer(other.positive, other.value - value);
    }
}

// Вычитание = сложение с отрицательным
Integer Integer::operator-(const Integer& other) const {
    return *this + (-other);
}

// Умножение
Integer Integer::operator*(const Integer& other) const {
    bool resPositive = (positive == other.positive);
    return Integer(resPositive, value * other.value);
}

// Деление (целочисленное)
Integer Integer::operator/(const Integer& other) const {
    if (other.value == 0) throw std::runtime_error("Деление на ноль!");
    bool resPositive = (positive == other.positive);
    return Integer(resPositive, value / other.value);
}

// Остаток от деления
Integer Integer::operator%(const Integer& other) const {
    if (other.value == 0) throw std::runtime_error("Деление на ноль!");
    return Integer(positive, value % other.value);
}

// Присваивающие операторы
Integer& Integer::operator+=(const Integer& other) { *this = *this + other; return *this; }
Integer& Integer::operator-=(const Integer& other) { *this = *this - other; return *this; }
Integer& Integer::operator*=(const Integer& other) { *this = *this * other; return *this; }
Integer& Integer::operator/=(const Integer& other) { *this = *this / other; return *this; }
Integer& Integer::operator%=(const Integer& other) { *this = *this % other; return *this; }

// Инкремент / декремент
Integer& Integer::operator++() { *this = *this + Integer(true, 1); return *this; }
Integer Integer::operator++(int) { Integer old = *this; ++(*this); return old; }
Integer& Integer::operator--() { *this = *this - Integer(true, 1); return *this; }
Integer Integer::operator--(int) { Integer old = *this; --(*this); return old; }

// Сравнение
bool Integer::operator==(const Integer& other) const {
    return positive == other.positive && value == other.value;
}
bool Integer::operator!=(const Integer& other) const { return !(*this == other); }
bool Integer::operator<(const Integer& other) const {
    if (positive != other.positive) return positive == false; // отрицательное меньше положительного
    if (positive == true) return value < other.value;
    else return value > other.value; // для отрицательных чисел: больше по модулю – меньше
}
bool Integer::operator<=(const Integer& other) const { return *this < other || *this == other; }
bool Integer::operator>(const Integer& other) const { return !(*this <= other); }
bool Integer::operator>=(const Integer& other) const { return !(*this < other); }

std::string Integer::toString() const {
    std::string s = (positive ? "" : "-");
    s += std::to_string(value);
    return s;
}