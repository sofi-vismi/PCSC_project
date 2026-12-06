
#include <gtest/gtest.h>

#include "point.hpp"

/**  check a + b, a - b, 2.0 * a == a * 2.0, a / 2.0,
 */



// Addition sums the points coordinate by coordinate.
TEST(PointTest, AdditionDim1) {
  const Point<1> a({1.5});
  const Point<1> b({-4.0});

  const Point<1> sum = a + b;

  EXPECT_DOUBLE_EQ(sum[0], -2.5);
}

TEST(PointTest, AdditionDim3) {
  const Point<3> a({1.0, 2.0, 3.0});
  const Point<3> b({10.0, -20.0, 0.5});

  const Point<3> sum = a + b;

  EXPECT_DOUBLE_EQ(sum[0], 11.0);
  EXPECT_DOUBLE_EQ(sum[1], -18.0);
  EXPECT_DOUBLE_EQ(sum[2], 3.5);
}

// Subtraction subtracts the points coordinate by coordinate.
TEST(PointTest, SubtractionDim1) {
  const Point<1> a({1.5});
  const Point<1> b({-4.0});

  const Point<1> diff = a - b;

  EXPECT_DOUBLE_EQ(diff[0], 5.5);
}

TEST(PointTest, SubtractionDim3) {
  const Point<3> a({1.0, 2.0, 3.0});
  const Point<3> b({10.0, -20.0, 0.5});

  const Point<3> diff = a - b;

  EXPECT_DOUBLE_EQ(diff[0], -9.0);
  EXPECT_DOUBLE_EQ(diff[1], 22.0);
  EXPECT_DOUBLE_EQ(diff[2], 2.5);
}

// A point minus itself is the origin.
TEST(PointTest, SubtractionOfSamePointGivesOrigin) {
  const Point<3> a({1.0, -2.0, 3.5});

  const Point<3> diff = a - a;

  for (std::size_t i = 0; i < 3; ++i) {
    EXPECT_DOUBLE_EQ(diff[i], 0.0);
  }
}
// Multiplication by a scalar on the right scales every coordinate.
TEST(PointTest, RightScalarMultiplicationDim1) {
  const Point<1> a({5.0});

  const Point<1> mul = a * 3.0;

  EXPECT_DOUBLE_EQ(mul[0], 15.0);
}

TEST(PointTest, RightScalarMultiplicationDim3) {
  const Point<3> a({1.0, -2.0, 3.5});

  const Point<3> mul = a * 3.0;

  EXPECT_DOUBLE_EQ(mul[0], 3.0);
  EXPECT_DOUBLE_EQ(mul[1], -6.0);
  EXPECT_DOUBLE_EQ(mul[2], 10.5);
}

// Scalar multiplication must give the same result on both sides.
TEST(PointTest, ScalarMultiplicationIsCommutative) {
  const Point<3> a({1.0, -2.0, 3.5});

  const Point<3> left = 3.0 * a;
  const Point<3> right = a * 3.0;

  for (std::size_t i = 0; i < 3; ++i) {
    EXPECT_DOUBLE_EQ(left[i], right[i]);
  }
}

// Division by a scalar divides every coordinate.
TEST(PointTest, ScalarDivisionDim1) {
  const Point<1> a({3.0});

  const Point<1> div = a / 4.0;

  EXPECT_DOUBLE_EQ(div[0], 0.75);
}

TEST(PointTest, ScalarDivisionDim3) {
  const Point<3> a({2.0, -6.0, 10.0});

  const Point<3> div = a / 4.0;

  EXPECT_DOUBLE_EQ(div[0], 0.5);
  EXPECT_DOUBLE_EQ(div[1], -1.5);
  EXPECT_DOUBLE_EQ(div[2], 2.5);
}