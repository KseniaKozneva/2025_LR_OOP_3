#ifndef TRAPEZOID_H
#define TRAPEZOID_H

#include "figure.h"
#include <iostream>

class Trapezoid : public Figure
{
public:
    Trapezoid();
    Trapezoid(const Trapezoid& src);
    Trapezoid(Trapezoid&& src) noexcept;
    Trapezoid& operator=(const Trapezoid& src);
    Trapezoid& operator=(Trapezoid&& src) noexcept;
    virtual void output(std::ostream& os) const override;
    virtual void input(std::istream& is) override;
    virtual Point getCentroid() const override;
    virtual double calculateArea() const override;
    virtual operator double() const override;
    virtual bool operator==(const Figure& otherFig) const override;
    virtual bool operator!=(const Figure& otherFig) const override;
    virtual bool checkValidity() const override;
    virtual ~Trapezoid();
private:
    Point* corners{nullptr};
    int vertexCount{4};
    // Вспомогательные функции
    double computeLength(const Point& pt1, const Point& pt2) const;
    bool checkParallel(const Point& a1, const Point& a2, const Point& b1, const Point& b2) const;
    double computePolygonArea() const;
};

#endif