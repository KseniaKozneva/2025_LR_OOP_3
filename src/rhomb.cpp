#include "../include/rhomb.h"
#include <cmath>

Rhomb::Rhomb() {
    corners = new Point[vertexCount];
}

Rhomb::Rhomb(const Rhomb& src) : vertexCount(src.vertexCount) {
    corners = new Point[vertexCount];
    for (int i = 0; i < vertexCount; ++i) corners[i] = src.corners[i];
}

Rhomb::Rhomb(Rhomb&& src) noexcept : corners(src.corners), vertexCount(src.vertexCount) {
    src.corners = nullptr;
    src.vertexCount = 0;
}

Rhomb& Rhomb::operator=(const Rhomb& src) {
    if (this == &src) return *this;
    delete[] corners;
    vertexCount = src.vertexCount;
    corners = new Point[vertexCount];
    for (int i = 0; i < vertexCount; ++i) corners[i] = src.corners[i];
    return *this;
}

Rhomb& Rhomb::operator=(Rhomb&& src) noexcept {
    if (this == &src) return *this;
    delete[] corners;
    vertexCount = src.vertexCount;
    corners = src.corners;
    src.corners = nullptr;
    src.vertexCount = 0;
    return *this;
}

void Rhomb::output(std::ostream& os) const {
    for (int i = 0; i < vertexCount; ++i) os << corners[i] << " ";
}

void Rhomb::input(std::istream& is) {
    if (is.rdbuf() == std::cin.rdbuf()) {
        std::cout << "Input 4 rhombus vertices (x y format, separated by spaces):\n";
    }
    for (int i = 0; i < vertexCount; ++i) is >> corners[i];
    if (!checkValidity()) {
        throw std::invalid_argument("Invalid rhombus vertices provided!");
    }
}

Point Rhomb::getCentroid() const {
    double centerX = 0.0, centerY = 0.0;
    for (int i = 0; i < vertexCount; ++i) {
        centerX += corners[i].coordX;
        centerY += corners[i].coordY;
    }
    return Point{centerX / vertexCount, centerY / vertexCount};
}

double Rhomb::calculateArea() const {
    double diagonal1 = corners[0].computeDistance(corners[2]);
    double diagonal2 = corners[1].computeDistance(corners[3]);
    return diagonal1 * diagonal2 / 2.0;
}

Rhomb::operator double() const {
    return calculateArea();
}

bool Rhomb::operator==(const Figure& otherFig) const {
    const Rhomb* otherRomb = dynamic_cast<const Rhomb*>(&otherFig);
    if (!otherRomb) return false;
    for (int offset = 0; offset < vertexCount; ++offset) {
        bool isMatch = true;
        for (int i = 0; i < vertexCount; ++i) {
            int shiftedIndex = (i + offset) % vertexCount;
            if (corners[i].coordX != otherRomb->corners[shiftedIndex].coordX ||
                corners[i].coordY != otherRomb->corners[shiftedIndex].coordY) {
                isMatch = false;
                break;
            }
        }
        if (isMatch) return true;
    }
    return false;
}

bool Rhomb::operator!=(const Figure& otherFig) const {
    return !(otherFig == *this);
}

bool Rhomb::checkValidity() const {
    // Проверка на уникальность точек
    for (int i = 0; i < vertexCount; ++i) {
        for (int j = i + 1; j < vertexCount; ++j) {
            if (corners[i].coordX == corners[j].coordX &&
                corners[i].coordY == corners[j].coordY) {
                return false;
            }
        }
    }
    
    // Проверка равности всех сторон
    double sideA = corners[0].computeDistance(corners[1]);
    double sideB = corners[1].computeDistance(corners[2]);
    double sideC = corners[2].computeDistance(corners[3]);
    double sideD = corners[3].computeDistance(corners[0]);
    
    return std::abs(sideA - sideB) < 1e-6 && 
           std::abs(sideB - sideC) < 1e-6 &&
           std::abs(sideC - sideD) < 1e-6;
}

Rhomb::~Rhomb() {
    delete[] corners;
}