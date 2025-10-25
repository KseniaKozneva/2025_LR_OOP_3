#ifndef RHOMB_H
#define RHOMB_H

#include "figure.h"

class Rhomb : public Figure
{
public:
    Rhomb();
    Rhomb(const Rhomb& src);
    Rhomb(Rhomb&& src) noexcept;
    Rhomb& operator=(const Rhomb& src);
    Rhomb& operator=(Rhomb&& src) noexcept;
    virtual void output(std::ostream& os) const override;
    virtual void input(std::istream& is) override;
    virtual Point getCentroid() const override;
    virtual double calculateArea() const override;
    virtual operator double() const override;
    virtual bool operator==(const Figure& otherFig) const override;
    virtual bool operator!=(const Figure& otherFig) const override;
    virtual bool checkValidity() const override;
    ~Rhomb();
private:
    Point* corners{nullptr};
    int vertexCount{4};
};

#endif