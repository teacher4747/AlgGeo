
#include "Segment.h"
#include <cmath>

Segment::Segment() : p1(std::make_unique<Point2d>()), p2(std::make_unique<Point2d>()) {}

Segment::Segment(const Point2d& a, const Point2d& b)
    : p1(std::make_unique<Point2d>(a)), p2(std::make_unique<Point2d>(b)) {
}

Segment::Segment(const Segment& other)
    : p1(std::make_unique<Point2d>(*other.p1)), p2(std::make_unique<Point2d>(*other.p2)) {
}

Segment::Segment(Segment&& other) noexcept
    : p1(std::move(other.p1)), p2(std::move(other.p2)) {
}

Segment& Segment::operator=(const Segment& other) {
    if (this != &other) {
        p1 = std::make_unique<Point2d>(*other.p1);
        p2 = std::make_unique<Point2d>(*other.p2);
    }
    return *this;
}
Segment& Segment::operator=(Segment&& other) noexcept {
    if (this != &other) {
        p1 = std::move(other.p1);
        p2 = std::move(other.p2);
    }
    return *this;
}

bool Segment::operator==(const Segment& other) const {
    return (*p1 == *other.p1 && *p2 == *other.p2) ||
        (*p1 == *other.p2 && *p2 == *other.p1);
}

bool Segment::intersects(const Segment& other) const {
    // Преобразуем в double для простоты вычислений 
    double x1 = std::stod(p1->getX().toString());
    double y1 = std::stod(p1->getY().toString());
    double x2 = std::stod(p2->getX().toString());
    double y2 = std::stod(p2->getY().toString());
    double x3 = std::stod(other.p1->getX().toString());
    double y3 = std::stod(other.p1->getY().toString());
    double x4 = std::stod(other.p2->getX().toString());
    double y4 = std::stod(other.p2->getY().toString());

    // Стандартный алгоритм проверки пересечения отрезков
    double d1 = (x2 - x1) * (y3 - y1) - (y2 - y1) * (x3 - x1);
    double d2 = (x2 - x1) * (y4 - y1) - (y2 - y1) * (x4 - x1);
    double d3 = (x4 - x3) * (y1 - y3) - (y4 - y3) * (x1 - x3);
    double d4 = (x4 - x3) * (y2 - y3) - (y4 - y3) * (x2 - x3);

    if (d1 == 0 && d2 == 0 && d3 == 0 && d4 == 0) {
        // Отрезки на одной прямой – проверяем перекрытие проекций
        double maxX1 = std::max(x1, x2), minX1 = std::min(x1, x2);
        double maxY1 = std::max(y1, y2), minY1 = std::min(y1, y2);
        double maxX2 = std::max(x3, x4), minX2 = std::min(x3, x4);
        double maxY2 = std::max(y3, y4), minY2 = std::min(y3, y4);
        return (maxX1 >= minX2 && maxX2 >= minX1 && maxY1 >= minY2 && maxY2 >= minY1);
    }
    return (d1 * d2 < 0) && (d3 * d4 < 0);
}

Real Segment::length() const {
    return p1->distanceTo(*p2);
}