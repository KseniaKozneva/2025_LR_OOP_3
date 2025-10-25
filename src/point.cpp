#include "../include/point.h"
#include <cmath>

Point::Point(double xVal, double yVal) : coordX(xVal), coordY(yVal)
{
}

double Point::computeDistance(const Point& otherPt) const {
    return std::sqrt((coordX - otherPt.coordX)*(coordX - otherPt.coordX) + 
                     (coordY - otherPt.coordY)*(coordY - otherPt.coordY));
}