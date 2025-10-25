#ifndef FIGUREARRAY_H
#define FIGUREARRAY_H

#include <iostream>
#include <memory>
#include <stdexcept>

#include "figure.h"

class FigureArray {
public:
    FigureArray();
    ~FigureArray() = default;
    FigureArray(const FigureArray&) = delete;
    FigureArray& operator=(const FigureArray&) = delete;
    void add(std::unique_ptr<Figure> figure);
    void erase(size_t idx);
    Figure& operator[](size_t idx);
    const Figure& operator[](size_t idx) const;
    void displayAreas() const;
    void displayCentroids() const;
    double computeTotalArea() const;
    size_t currentSize() const;
private:
    std::unique_ptr<std::unique_ptr<Figure>[]> storage;
    size_t elementCount;
    size_t maxCapacity;
    void expandStorage();
};

#endif