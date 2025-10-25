#include <gtest/gtest.h>
#include "../include/point.h"
#include "../include/rhomb.h"
#include "../include/pentagon.h"
#include "../include/trapezoid.h"
#include "../include/array.h"
#include <cmath>
#include <memory>

// Тесты для Point
TEST(PointTest, BasicFunctionality) {
    Point p1(3, 4);
    Point p2(0, 0);
    
    EXPECT_DOUBLE_EQ(p1.computeDistance(p2), 5.0);
    
    std::stringstream ss;
    ss << p1;
    EXPECT_EQ(ss.str(), "(3, 4)");
}

// Тесты для Rhomb
TEST(RhombTest, AreaAndCenter) {
    Rhomb r;
    std::stringstream ss("0 0 1 1 2 0 1 -1");
    ss >> r;
    
    EXPECT_NEAR(static_cast<double>(r), 2.0, 1e-6);
    
    Point center = r.getCentroid();
    EXPECT_NEAR(center.coordX, 1.0, 1e-6);
    EXPECT_NEAR(center.coordY, 0.0, 1e-6);
}

TEST(RhombTest, InvalidPoints) {
    Rhomb r;
    std::stringstream ss("0 0 1 1 2 2 3 3");
    
    EXPECT_THROW(ss >> r, std::invalid_argument);
}

// Тесты для Pentagon
TEST(PentagonTest, BasicFunctionality) {
    Pentagon p;
    std::stringstream ss("0 1 0.951 0.309 0.588 -0.809 -0.588 -0.809 -0.951 0.309");
    ss >> p;
    
    Point center = p.getCentroid();
    EXPECT_NEAR(center.coordX, 0.0, 1e-6);
    EXPECT_NEAR(center.coordY, 0.0, 1e-6);
    EXPECT_GT(static_cast<double>(p), 0.0);
}

// Тесты для Trapezoid
TEST(TrapezoidTest, ValidTrapezoid) {
    Trapezoid t;
    std::stringstream ss("0 0 4 0 3 2 1 2");
    ss >> t;
    
    EXPECT_NEAR(static_cast<double>(t), 6.0, 1e-6);
    
    Point center = t.getCentroid();
    EXPECT_NEAR(center.coordX, 2.0, 1e-6);
    EXPECT_NEAR(center.coordY, 1.0, 1e-6);
}


// Тесты для FigureArray
TEST(FigureArrayTest, AddAndRemove) {
    FigureArray arr;
    
    auto rhomb = std::make_unique<Rhomb>();
    std::stringstream ss("0 0 1 1 2 0 1 -1");
    ss >> *rhomb;
    
    arr.add(std::move(rhomb));
    EXPECT_EQ(arr.currentSize(), 1);
    
    arr.erase(0);
    EXPECT_EQ(arr.currentSize(), 0);
}

TEST(FigureArrayTest, TotalArea) {
    FigureArray arr;
    
    auto rhomb = std::make_unique<Rhomb>();
    std::stringstream ss1("0 0 1 1 2 0 1 -1");
    ss1 >> *rhomb;
    arr.add(std::move(rhomb));
    
    auto trapezoid = std::make_unique<Trapezoid>();
    std::stringstream ss2("0 0 4 0 3 2 1 2");
    ss2 >> *trapezoid;
    arr.add(std::move(trapezoid));
    
    EXPECT_NEAR(arr.computeTotalArea(), 8.0, 1e-6);
}

TEST(FigureArrayTest, OutOfBounds) {
    FigureArray arr;
    EXPECT_THROW(arr[0], std::out_of_range);
    EXPECT_THROW(arr.erase(0), std::out_of_range);
}

// Тесты полиморфизма
TEST(PolymorphismTest, BaseClassInterface) {
    std::unique_ptr<Figure> fig = std::make_unique<Rhomb>();
    std::stringstream ss("0 0 1 1 2 0 1 -1");
    ss >> *fig;
    
    EXPECT_NO_THROW(fig->getCentroid());
    EXPECT_GT(static_cast<double>(*fig), 0.0);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}