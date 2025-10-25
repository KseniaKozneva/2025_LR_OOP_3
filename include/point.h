#ifndef POINT_H
#define POINT_H

#include <iostream>

class Point
{
    friend std::ostream& operator<<(std::ostream& os, const Point& pt);
    friend std::istream& operator>>(std::istream& is, Point& pt);

public:
    double coordX{0.0}, coordY{0.0};
    Point() = default;
    Point(double xVal, double yVal);
    double computeDistance(const Point& otherPt) const;
    ~Point() = default;
};

inline std::ostream& operator<<(std::ostream& os, const Point& pt) {
    return os << "(" << pt.coordX << ", " << pt.coordY << ")";
}

inline std::istream& operator>>(std::istream& is, Point& pt) {
    return is >> pt.coordX >> pt.coordY;
}

#endif