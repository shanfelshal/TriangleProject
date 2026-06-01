#pragma once
#include <iostream>
#include "point.h"

class Triangle {
private:
    Point p1, p2, p3;

public:
    Triangle();
    Triangle(Point a, Point b, Point c);

    double perimeter() const;
    double area() const;

    bool operator<(const Triangle& other) const;
    friend std::ostream& operator<<(std::ostream& os, const Triangle& t);
};