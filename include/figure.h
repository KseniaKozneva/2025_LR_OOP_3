#ifndef FIGURE_H
#define FIGURE_H

#include <iostream>
#include <string.h>
#include <string_view>

#include "point.h"

class Figure
{
    friend std::ostream& operator<<(std::ostream& os, const Figure& fig);
    friend std::istream& operator>>(std::istream& is, Figure& fig);

protected:
    Figure() = default;
    virtual void output(std::ostream& os) const = 0;
    virtual void input(std::istream& is) = 0;
    virtual bool checkValidity() const = 0;

public:
    virtual ~Figure() = default;
    virtual Point getCentroid() const = 0;
    virtual double calculateArea() const = 0;
    virtual operator double() const = 0;
    virtual bool operator==(const Figure& otherFig) const = 0;
    virtual bool operator!=(const Figure& otherFig) const = 0;
};

inline std::ostream& operator<<(std::ostream& os, const Figure& figure) {
    figure.output(os);
    return os;
}

inline std::istream& operator>>(std::istream& is, Figure& figure) {
    figure.input(is);
    return is;
}

#endif