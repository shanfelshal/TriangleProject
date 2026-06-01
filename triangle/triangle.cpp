#include "triangle.h"
#include "MyException.h"
#include <cmath>

Triangle::Triangle() : p1{0,0}, p2{0,1}, p3{1,0} {}

Triangle::Triangle(Point a, Point b, Point c) : p1(a), p2(b), p3(c) {
    if (area() == 0) {
        throw MyException("Triangle doesn`t exist");
    }
}

double Triangle::perimeter() const {
    return p1.distanceTo(p2) + p2.distanceTo(p3) + p3.distanceTo(p1);
}

double Triangle::area() const {
    double p = perimeter() / 2.0;
    double a = p1.distanceTo(p2);
    double b = p2.distanceTo(p3);
    double c = p3.distanceTo(p1);
    return std::sqrt(p * (p - a) * (p - b) * (p - c));
}

bool Triangle::operator<(const Triangle& other) const {
    return this->area() < other.area();
}

std::ostream& operator<<(std::ostream& os, const Triangle& t) {
    os << "Triangle(S=" << t.area() << ", P=" << t.perimeter() << ")";
    return os;
}