#include "../include/trapezoid.h"
#include <cmath>
#include <stdexcept>
#include <algorithm>


constexpr double TOLERANCE = 1e-9;

Trapezoid::Trapezoid() : vertexCount(4) {
    corners = new Point[vertexCount];
}


Trapezoid::Trapezoid(const Trapezoid& src) : vertexCount(src.vertexCount) {
    corners = new Point[vertexCount];
    for (int i = 0; i < vertexCount; ++i) corners[i] = src.corners[i];
}

Trapezoid::Trapezoid(Trapezoid&& src) noexcept : corners(src.corners), vertexCount(src.vertexCount) {
    src.corners = nullptr;
    src.vertexCount = 0;
}


Trapezoid& Trapezoid::operator=(const Trapezoid& src) {
    if (this == &src) return *this;
    delete[] corners;
    vertexCount = src.vertexCount;
    corners = new Point[vertexCount];
    for (int i = 0; i < vertexCount; ++i) corners[i] = src.corners[i];
    return *this;
}


Trapezoid& Trapezoid::operator=(Trapezoid&& src) noexcept {
    if (this == &src) return *this;
    delete[] corners;
    corners = src.corners;
    vertexCount = src.vertexCount;
    src.corners = nullptr;
    src.vertexCount = 0;
    return *this;
}


void Trapezoid::input(std::istream& is) {
    if (is.rdbuf() == std::cin.rdbuf()) {
        std::cout << "Input 4 trapezoid vertices (x y format):\n";
    }

    for (int i = 0; i < vertexCount; ++i) {
        if (!(is >> corners[i].coordX >> corners[i].coordY)) {
            throw std::invalid_argument("Incorrect input data format");
        }
    }

    if (!checkValidity()) {
        throw std::invalid_argument("Provided points don't form a valid trapezoid!");
    }
}


void Trapezoid::output(std::ostream& os) const {
    os << "Trapezoid vertices: ";
    for (int i = 0; i < vertexCount; ++i) {
        os << "(" << corners[i].coordX << ", " << corners[i].coordY << ")";
        if (i < vertexCount - 1) os << " ";
    }
}

// Геометрический центр
Point Trapezoid::getCentroid() const {
    double centerX = 0.0, centerY = 0.0;
    for (int i = 0; i < vertexCount; ++i) {
        centerX += corners[i].coordX;
        centerY += corners[i].coordY;
    }
    return Point{centerX / vertexCount, centerY / vertexCount};
}

// Площадь через формулу Гаусса
double Trapezoid::calculateArea() const {
    return computePolygonArea();
}

// Приведение к double
Trapezoid::operator double() const {
    return calculateArea();
}

// Сравнение на равенство
bool Trapezoid::operator==(const Figure& otherFig) const {
    const Trapezoid* otherTrap = dynamic_cast<const Trapezoid*>(&otherFig);
    if (!otherTrap) return false;

    auto pointsEqual = [](const Point& p1, const Point& p2) {
        return std::abs(p1.coordX - p2.coordX) < TOLERANCE && 
               std::abs(p1.coordY - p2.coordY) < TOLERANCE;
    };

    // Проверяем все циклические сдвиги и оба направления
    for (int direction = 0; direction < 2; ++direction) {
        for (int offset = 0; offset < vertexCount; ++offset) {
            bool matches = true;
            for (int i = 0; i < vertexCount; ++i) {
                int j = (direction == 0) ? (i + offset) % vertexCount : 
                                         (offset - i + vertexCount) % vertexCount;
                if (!pointsEqual(corners[i], otherTrap->corners[j])) {
                    matches = false;
                    break;
                }
            }
            if (matches) return true;
        }
    }
    return false;
}

// Сравнение на неравенство
bool Trapezoid::operator!=(const Figure& otherFig) const {
    return !(*this == otherFig);
}

// Валидация трапеции
bool Trapezoid::checkValidity() const {
    // 1. Проверка на совпадающие точки
    for (int i = 0; i < vertexCount; ++i) {
        for (int j = i + 1; j < vertexCount; ++j) {
            if (computeLength(corners[i], corners[j]) < TOLERANCE) {
                return false;
            }
        }
    }

    // 2. Проверка: хотя бы одна пара сторон параллельна
    bool parallel1 = checkParallel(corners[0], corners[1], corners[2], corners[3]);
    bool parallel2 = checkParallel(corners[0], corners[2], corners[1], corners[3]);
    bool parallel3 = checkParallel(corners[0], corners[3], corners[1], corners[2]);

    if (!(parallel1 || parallel2 || parallel3)) {
        return false; // Нет параллельных сторон
    }

    // 3. Площадь должна быть положительной
    return calculateArea() > TOLERANCE;
}

// Деструктор
Trapezoid::~Trapezoid() {
    delete[] corners;
}

// Вспомогательные методы

// Расстояние между двумя точками
double Trapezoid::computeLength(const Point& pt1, const Point& pt2) const {
    double dx = pt1.coordX - pt2.coordX;
    double dy = pt1.coordY - pt2.coordY;
    return std::sqrt(dx * dx + dy * dy);
}

// Проверка параллельности двух отрезков
bool Trapezoid::checkParallel(const Point& a1, const Point& a2, 
                             const Point& b1, const Point& b2) const {
    double dx1 = a2.coordX - a1.coordX;
    double dy1 = a2.coordY - a1.coordY;
    double dx2 = b2.coordX - b1.coordX;
    double dy2 = b2.coordY - b1.coordY;
    
    // Векторное произведение = 0 → параллельны
    return std::abs(dx1 * dy2 - dx2 * dy1) < TOLERANCE;
}

// Площадь многоугольника по формуле Гаусса
double Trapezoid::computePolygonArea() const {
    double areaValue = 0.0;
    for (int i = 0; i < vertexCount; ++i) {
        int nextIdx = (i + 1) % vertexCount;
        areaValue += corners[i].coordX * corners[nextIdx].coordY;
        areaValue -= corners[nextIdx].coordX * corners[i].coordY;
    }
    return std::abs(areaValue) / 2.0;
}