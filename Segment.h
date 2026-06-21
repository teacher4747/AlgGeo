
#ifndef SEGMENT_H
#define SEGMENT_H

#include "Point2d.h"
#include <memory>

// Отрезок, содержащий две точки (умные указатели для автоматического управления памятью)
class Segment {
private:
    std::unique_ptr<Point2d> p1;
    std::unique_ptr<Point2d> p2;

public:
    // Конструкторы (правило пяти)
    Segment();                                      // пустой отрезок (точки (0,0))
    Segment(const Point2d& a, const Point2d& b);    // создаёт копии точек
    Segment(const Segment& other);                  // копирование
    Segment(Segment&& other) noexcept;              // перемещение
    ~Segment() = default;                           // деструктор

    Segment& operator=(const Segment& other);       // присваивание копированием
    Segment& operator=(Segment&& other) noexcept;   // присваивание перемещением

    bool operator==(const Segment& other) const;    // одинаковые координаты (порядок не важен)
    bool intersects(const Segment& other) const;    // пересекаются ли отрезки
    Real length() const;                            // длина отрезка

    Point2d getP1() const { return *p1; }
    Point2d getP2() const { return *p2; }
};

#endif