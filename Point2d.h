
#ifndef POINT2D_H
#define POINT2D_H

#include "Real.h"

// Точка на плоскости с координатами Real
class Point2d {
private:
    Real x, y;
public:
    Point2d();                                // (0,0)
    Point2d(const Real& x, const Real& y);    // с параметрами
    virtual ~Point2d() = default;             // виртуальный деструктор

    Real getX() const { return x; }
    Real getY() const { return y; }
    void setX(const Real& newX) { x = newX; }
    void setY(const Real& newY) { y = newY; }

    bool operator==(const Point2d& other) const;
    bool isSame(const Point2d& other) const;     // идентичность
    Real distanceTo(const Point2d& other) const; // расстояние между точками
};

#endif