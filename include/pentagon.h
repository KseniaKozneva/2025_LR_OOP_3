#ifndef PENTAGON_H
#define PENTAGON_H

#include "figure.h"

class Pentagon : public Figure
{
public:
    Pentagon();
    Pentagon(const Pentagon& src);
    Pentagon(Pentagon&& src) noexcept;
    Pentagon& operator=(const Pentagon& src);
    Pentagon& operator=(Pentagon&& src) noexcept;
    virtual void output(std::ostream& os) const override;
    virtual void input(std::istream& is) override;
    virtual Point getCentroid() const override;
    virtual double calculateArea() const override;
    virtual operator double() const override;
    virtual bool operator==(const Figure& otherFig) const override;
    virtual bool operator!=(const Figure& otherFig) const override;
    virtual bool checkValidity() const override;
    ~Pentagon();
private:
    Point* corners{nullptr};
    int vertexCount{5};
};

#endif