#pragma once

class Point {
    public:
        double x, y;
        double distanceTo(const Point& other) const;
};