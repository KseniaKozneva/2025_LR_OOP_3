#include "../include/pentagon.h"
#include <cmath>

Pentagon::Pentagon() {
    corners = new Point[vertexCount];
}

Pentagon::Pentagon(const Pentagon& src) : vertexCount(src.vertexCount) {
    corners = new Point[vertexCount];
    for (int i = 0; i < vertexCount; ++i) corners[i] = src.corners[i];
}

Pentagon::Pentagon(Pentagon&& src) noexcept : corners(src.corners), vertexCount(src.vertexCount) {
    src.corners = nullptr;
    src.vertexCount = 0;
}

Pentagon& Pentagon::operator=(const Pentagon& src) {
    if (this == &src) return *this;

    delete[] corners;

    vertexCount = src.vertexCount;
    corners = new Point[vertexCount];
    for (int i = 0; i < vertexCount; ++i) corners[i] = src.corners[i];

    return *this;
}

Pentagon& Pentagon::operator=(Pentagon&& src) noexcept {
    if (this == &src) return *this;

    delete[] corners;

    vertexCount = src.vertexCount;
    corners = src.corners;

    src.corners = nullptr;
    src.vertexCount = 0;

    return *this;
}

void Pentagon::output(std::ostream& os) const {
    for (int i = 0; i < vertexCount; ++i) os << corners[i] << " ";
}

void Pentagon::input(std::istream& is) {
    if (is.rdbuf() == std::cin.rdbuf()) {
        std::cout << "Input 5 pentagon vertices (x y format, separated by spaces):\n";
    }

    for (int i = 0; i < vertexCount; ++i) is >> corners[i];
    if (!checkValidity()) {
        throw std::invalid_argument("Invalid pentagon vertices provided!");
    }
}

Point Pentagon::getCentroid() const {
    double centerX = 0.0, centerY = 0.0;
    for (int i = 0; i < vertexCount; ++i) {
        centerX += corners[i].coordX;
        centerY += corners[i].coordY;
    }
    return Point{centerX / vertexCount, centerY / vertexCount};
}

double Pentagon::calculateArea() const {
    double polygonArea = 0.0;
    for (int i = 0; i < vertexCount; ++i) {
        int nextIdx = (i + 1) % vertexCount;
        polygonArea += corners[i].coordX * corners[nextIdx].coordY;
        polygonArea -= corners[nextIdx].coordX * corners[i].coordY;
    }
    return std::abs(polygonArea) / 2.0;
}

Pentagon::operator double() const {
    return calculateArea();
}

bool Pentagon::operator==(const Figure& otherFig) const {
    const Pentagon* otherPent = dynamic_cast<const Pentagon*>(&otherFig);
    if (!otherPent) return false;

    for (int offset = 0; offset < vertexCount; ++offset) {
        bool isMatch = true;
        for (int i = 0; i < vertexCount; ++i) {
            int shiftedIndex = (i + offset) % vertexCount;
            if (corners[i].coordX != otherPent->corners[shiftedIndex].coordX ||
                corners[i].coordY != otherPent->corners[shiftedIndex].coordY) {
                isMatch = false;
                break;
            }
        }
        if (isMatch) return true;
    }
    return false;
}

bool Pentagon::operator!=(const Figure& otherFig) const {
    return !(otherFig == *this);
}

bool Pentagon::checkValidity() const {
    for (int i = 0; i < vertexCount; ++i) {
        for (int j = i + 1; j < vertexCount; ++j) {
            if (corners[i].coordX == corners[j].coordX &&
                corners[i].coordY == corners[j].coordY) {
                return false;
            }
        }
    }

    double baseSide = corners[0].computeDistance(corners[1]);
    for (int i = 0; i < vertexCount; ++i) {
        int nextIdx = (i + 1) % vertexCount;
        double currentSide = corners[i].computeDistance(corners[nextIdx]);
        if (std::abs(currentSide - baseSide) > 1) return false;
    }
    return true;
}

Pentagon::~Pentagon() {
    delete[] corners;
}