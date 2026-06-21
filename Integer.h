#ifndef INTEGER_H
#define INTEGER_H

#include <string>
#include <vector>

// Класс для целых чисел с раздельным хранением знака и модуля
class Integer {
private:
    bool positive;      // true = число >= 0, false = число < 0
    long long value;    // абсолютное значение (неотрицательное)

public:
    // 1. Конструкторы
    Integer();                                     // по умолчанию 0
    Integer(bool pos, long long val);              // знак + модуль
    Integer(int v);                                // из int
    Integer(double v);                             // из double (отбрасывает дробную часть)
    Integer(bool v);                               // из bool (true → 1, false → 0)
    Integer(const std::string& str);               // из строки "-123" или "+456"

    // 2. Методы доступа
    bool isPositive() const { return positive; }
    long long getValue() const { return value; }
    void setPositive(bool p) { positive = p; }
    void setValue(long long v) { value = v; }

    // 3. Методы-предикаты (проверки свойств)
    bool isEven() const;                   // чётное
    bool isOdd() const;                    // нечётное
    bool isNegative() const;               // отрицательное
    bool isPositiveNumber() const;         // положительное (не ноль)
    bool isZero() const;                   // равно нулю
    bool isPrime() const;                  // простое
    static bool areCoprime(const Integer& a, const Integer& b); // взаимно простые
    bool isSameObject(const Integer& other) const { return this == &other; } // один объект?

    // 4. Статические методы для вычислений
    static Integer gcd(const Integer& a, const Integer& b);   // НОД
    static Integer lcm(const Integer& a, const Integer& b);   // НОК
    static std::vector<Integer> primeDivisors(const Integer& n); // простые делители

    // 5. Операторы
    Integer operator-() const;                 // унарный минус
    Integer operator+() const { return *this; }// унарный плюс

    Integer operator+(const Integer& other) const;
    Integer operator-(const Integer& other) const;
    Integer operator*(const Integer& other) const;
    Integer operator/(const Integer& other) const;   // целочисленное деление
    Integer operator%(const Integer& other) const;   // остаток

    Integer& operator+=(const Integer& other);
    Integer& operator-=(const Integer& other);
    Integer& operator*=(const Integer& other);
    Integer& operator/=(const Integer& other);
    Integer& operator%=(const Integer& other);

    // Инкремент / декремент
    Integer& operator++();    // префиксный ++x
    Integer operator++(int);  // постфиксный x++
    Integer& operator--();
    Integer operator--(int);

    // Сравнение
    bool operator==(const Integer& other) const;
    bool operator!=(const Integer& other) const;
    bool operator<(const Integer& other) const;
    bool operator<=(const Integer& other) const;
    bool operator>(const Integer& other) const;
    bool operator>=(const Integer& other) const;

    // Преобразование в строку
    std::string toString() const;
};

#endif