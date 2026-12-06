
#include <gtest/gtest.h>
#include <functional>

#include "quadMethod.hpp"
#include "cavalieri.hpp"
#include "midpoint.hpp"
#include "trapezoid.hpp"


/*  number of points  == product of the number of points for each axis
 *  -> both with same type and diffwerent type
 *
 *  sum of all the weigths is 2^DIM
 *  -> for each dimension
 * 
 *  check Cavalieri integrates correctly ∫∫x²y² = 4/9 in DIM 2
 */

class QuadMethodTest : public ::testing::Test {
  protected:
    Midpoint midpoint;
    Cavalieri cavalieri;
    Trapezoid trapezoid;
};

// Check sum of all the weigths is 2^DIM
TEST_F(QuadMethodTest, WeightsSumToAreaOfReferenceSquareDim2) {
    QuadMethod<2> same({std::cref(cavalieri), std::cref(cavalieri)});
    double sum = 0.0;
    for (const auto& p : same.getUnit()) 
        sum += p.weight;
    EXPECT_DOUBLE_EQ(sum, 4.0);

    QuadMethod<2> mixed({std::cref(midpoint), std::cref(cavalieri)});
    sum = 0.0;
    for (const auto& p : mixed.getUnit()) 
        sum += p.weight;
    EXPECT_DOUBLE_EQ(sum, 4.0);
}

TEST_F(QuadMethodTest, WeightsSumToAreaOfReferenceSquareDim1) {
    QuadMethod<1> q({std::cref(cavalieri)});
    double sum = 0.0;
    for (const auto& p : q.getUnit()) 
        sum += p.weight;
    EXPECT_DOUBLE_EQ(sum, 2.0);
}

TEST_F(QuadMethodTest, WeightsSumToAreaOfReferenceSquareDim3) {
    QuadMethod<3> same({std::cref(cavalieri), std::cref(cavalieri), std::cref(cavalieri)});
    double sum = 0.0;
    for (const auto& p : same.getUnit()) 
        sum += p.weight;
    EXPECT_DOUBLE_EQ(sum, 8.0);

    QuadMethod<3> mixed({std::cref(cavalieri), std::cref(midpoint), std::cref(trapezoid)});
    sum = 0.0;
    for (const auto& p : mixed.getUnit()) 
        sum += p.weight;
    EXPECT_DOUBLE_EQ(sum, 8.0);
}

// Check number of points  == product of the number of points for each axis
TEST_F(QuadMethodTest, CheckNumberOfPointsDim3){
    QuadMethod<3> same({std::cref(cavalieri), std::cref(cavalieri), std::cref(cavalieri)});
    EXPECT_EQ(same.getUnit().size(), 27.0);
    
    QuadMethod<3> mixed({std::cref(cavalieri), std::cref(midpoint), std::cref(trapezoid)});
    EXPECT_EQ(mixed.getUnit().size(), 6.0);


}

TEST_F(QuadMethodTest, CheckNumberOfPointsDim2){
    QuadMethod<2> q({std::cref(cavalieri), std::cref(cavalieri)});
    EXPECT_EQ(q.getUnit().size(), 9.0);
}

TEST_F(QuadMethodTest, CheckNumberOfPointsDim1){
    QuadMethod<1> q({std::cref(cavalieri)});
    EXPECT_EQ(q.getUnit().size(), 3.0);
}

// Cavalieri is exact up to degree 3 on each axis, so x^2 y^2 is exact.
TEST_F(QuadMethodTest, CavalieriIntegratesX2Y2Exactly) {
  const QuadMethod<2> q({std::cref(cavalieri), std::cref(cavalieri)});

  double integral = 0.0;
  for (const auto& p : q.getUnit()) {
    const double x = p.point[0];
    const double y = p.point[1];
    integral += p.weight * x * x * y * y;
  }

  // (∫ x^2 dx) * (∫ y^2 dy) = (2/3) * (2/3)
  EXPECT_DOUBLE_EQ(integral, 4.0 / 9.0);
}