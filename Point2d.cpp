
#include "Point2d.h"
#include <cmath>

Point2d::Point2d() : x(0), y(0) {}
Point2d::Point2d(const Real& x, const Real& y) : x(x), y(y) {}

bool Point2d::operator==(const Point2d& other) const {
    return x == other.x && y == other.y;
}
bool Point2d::isSame(const Point2d& other) const {
    return *this == other;
}
Real Point2d::distanceTo(const Point2d& other) const {
    Real dx = x - other.x;
    Real dy = y - other.y;
    // Для вычисления корня используем double
    double val = std::sqrt(std::stod(dx.toString()) * std::stod(dx.toString()) +
        std::stod(dy.toString()) * std::stod(dy.toString()));
    return Real(val);
}