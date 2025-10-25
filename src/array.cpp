#include "../include/array.h"
#include "../include/figure.h"
#include <iomanip>
#include <iostream>

FigureArray::FigureArray() : elementCount(0), maxCapacity(4) {
    storage = std::make_unique<std::unique_ptr<Figure>[]>(maxCapacity);
}

void FigureArray::add(std::unique_ptr<Figure> figure) {
    if (elementCount >= maxCapacity) expandStorage();
    storage[elementCount++] = std::move(figure);
}

void FigureArray::erase(size_t idx) {
    if (idx >= elementCount) throw std::out_of_range("Index invalid");
    storage[idx].reset();
    for (size_t i = idx; i < elementCount - 1; ++i) {
        storage[i] = std::move(storage[i + 1]);
    }
    storage[--elementCount].reset();
}

Figure& FigureArray::operator[](size_t idx) {
    if (idx >= elementCount) throw std::out_of_range("Index out of bounds");
    return *storage[idx];
}

const Figure& FigureArray::operator[](size_t idx) const {
    if (idx >= elementCount) throw std::out_of_range("Index out of bounds");
    return *storage[idx];
}

void FigureArray::displayAreas() const {
    std::cout << std::fixed << std::setprecision(2);
    for (size_t i = 0; i < elementCount; ++i) {
        std::cout << i << ": " << *storage[i]
                  << " | Area = " << double(*storage[i]) << std::endl;
    }
}

void FigureArray::displayCentroids() const {
    for (size_t i = 0; i < elementCount; ++i) {
        Point centroid = storage[i]->getCentroid();
        std::cout << i << ": Centroid = (" << centroid.coordX 
                  << ", " << centroid.coordY << ")" << std::endl;
    }
}

double FigureArray::computeTotalArea() const {
    double sumArea = 0;
    for (size_t i = 0; i < elementCount; ++i) {
        sumArea += double(*storage[i]);
    }
    return sumArea;
}

size_t FigureArray::currentSize() const {
    return elementCount;
}

void FigureArray::expandStorage() {
    maxCapacity *= 2;
    auto newStorage = std::make_unique<std::unique_ptr<Figure>[]>(maxCapacity);
    for (size_t i = 0; i < elementCount; ++i) {
        newStorage[i] = std::move(storage[i]);
    }
    storage = std::move(newStorage);
}