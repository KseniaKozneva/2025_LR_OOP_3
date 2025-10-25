#include "include/point.h"
#include "include/rhomb.h"
#include "include/pentagon.h"
#include "include/trapezoid.h"
#include "include/array.h"

#include <iostream>
#include <memory>
#include <sstream>

int main() {
    // Создаем тестовые точки
    Point point1(1, 2);
    Point point2(3, 5);
    std::cout << "Point 1: " << point1 << ", Point 2: " << point2 << std::endl;
    std::cout << "Distance between points: " << point1.computeDistance(point2) << std::endl;

    // Создаем контейнер для фигур
    FigureArray figureContainer;

    try {
        // Создаем и добавляем ромб
        std::cout << "\n=== Creating Rhombus ===" << std::endl;
        auto rhombusObj = std::make_unique<Rhomb>();
        std::cout << "Enter 4 vertices for rhombus (x y format):" << std::endl;
        std::cout << "Example input: 0 0 1 1 2 0 1 -1" << std::endl;
        std::cin >> *rhombusObj;
        figureContainer.add(std::move(rhombusObj));
        std::cout << "Rhombus added to container!" << std::endl;

        // Создаем и добавляем пятиугольник
        std::cout << "\n=== Creating Pentagon ===" << std::endl;
        auto pentagonObj = std::make_unique<Pentagon>();
        std::cout << "Enter 5 vertices for pentagon (x y format):" << std::endl;
        std::cout << "Example input: 0 0 1 2 3 1 2 -1 -1 0" << std::endl;
        std::cin >> *pentagonObj;
        figureContainer.add(std::move(pentagonObj));
        std::cout << "Pentagon added to container!" << std::endl;

        // Создаем и добавляем трапецию
        std::cout << "\n=== Creating Trapezoid ===" << std::endl;
        auto trapezoidObj = std::make_unique<Trapezoid>();
        std::cout << "Enter 4 vertices for trapezoid (x y format):" << std::endl;
        std::cout << "Example input: 0 0 4 0 3 2 1 2" << std::endl;
        std::cin >> *trapezoidObj;
        figureContainer.add(std::move(trapezoidObj));
        std::cout << "Trapezoid added to container!" << std::endl;

    } catch (const std::invalid_argument& ex) {
        std::cerr << "Figure creation error: " << ex.what() << std::endl;
        return 1;
    }

    // Выводим информацию о контейнере
    std::cout << "\n=== Container Status ===" << std::endl;
    std::cout << "Figures in container: " << figureContainer.currentSize() << std::endl;

    // Выводим площади всех фигур
    std::cout << "\n=== Figure Areas ===" << std::endl;
    figureContainer.displayAreas();

    // Выводим центры всех фигур
    std::cout << "\n=== Figure Centroids ===" << std::endl;
    figureContainer.displayCentroids();

    // Выводим общую площадь
    std::cout << "\n=== Total Area ===" << std::endl;
    std::cout << "Combined area of all figures: " << figureContainer.computeTotalArea() << std::endl;

    // Тестируем доступ к отдельным фигурам
    std::cout << "\n=== Testing Figure Access ===" << std::endl;
    if (figureContainer.currentSize() > 0) {
        try {
            Figure& firstFig = figureContainer[0];
            std::cout << "First figure: " << firstFig << std::endl;
            std::cout << "First figure centroid: " << firstFig.getCentroid() << std::endl;
            std::cout << "First figure area: " << static_cast<double>(firstFig) << std::endl;
        } catch (const std::out_of_range& ex) {
            std::cerr << "Figure access error: " << ex.what() << std::endl;
        }
    }

    // Тестируем удаление фигуры
    std::cout << "\n=== Testing Figure Removal ===" << std::endl;
    if (figureContainer.currentSize() > 1) {
        std::cout << "Removing figure at position 1..." << std::endl;
        try {
            figureContainer.erase(1);
            std::cout << "Updated figure count: " << figureContainer.currentSize() << std::endl;
            
            std::cout << "Updated areas:" << std::endl;
            figureContainer.displayAreas();
        } catch (const std::out_of_range& ex) {
            std::cerr << "Removal error: " << ex.what() << std::endl;
        }
    }

    // Тестируем автоматическое создание фигур
    std::cout << "\n=== Testing Automatic Creation ===" << std::endl;
    try {
        // Автоматическое создание ромба
        auto testRhomb = std::make_unique<Rhomb>();
        std::istringstream rhombInput("0 0 2 2 4 0 2 -2");
        rhombInput >> *testRhomb;
        
        if (testRhomb->checkValidity()) {
            std::cout << "Test rhomb created: " << *testRhomb << std::endl;
            std::cout << "Test rhomb centroid: " << testRhomb->getCentroid() << std::endl;
            std::cout << "Test rhomb area: " << static_cast<double>(*testRhomb) << std::endl;
        }

        // Автоматическое создание трапеции
        auto testTrap = std::make_unique<Trapezoid>();
        std::istringstream trapInput("0 0 5 0 4 3 1 3");
        trapInput >> *testTrap;
        
        if (testTrap->checkValidity()) {
            std::cout << "Test trapezoid created: " << *testTrap << std::endl;
            std::cout << "Test trapezoid centroid: " << testTrap->getCentroid() << std::endl;
            std::cout << "Test trapezoid area: " << static_cast<double>(*testTrap) << std::endl;
        }
        
    } catch (const std::exception& ex) {
        std::cerr << "Automatic test error: " << ex.what() << std::endl;
    }

    std::cout << "\n=== Program Execution Complete ===" << std::endl;
    return 0;
}