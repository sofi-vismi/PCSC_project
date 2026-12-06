/** getMin getMax over know box
 * 
 *  check subdivides gives rigth number of points
 * 
 *  check sum of volume of subdivided elements smae as original one
 * 
 *  check costructor throws error if given wrong amount of points
 */

#include <stdexcept>
#include <vector>

#include <gtest/gtest.h>

#include "element.hpp"
#include "point.hpp"

// The rectangle [0, 2] x [0, 4].
TEST(ElementTest, GetMinAndGetMaxReturnOppositeCorners) {
  const Element<2> box({Point<2>({0.0, 0.0}), Point<2>({2.0, 0.0}),
                        Point<2>({0.0, 4.0}), Point<2>({2.0, 4.0})});

  const Point<2> min = box.getMin();
  const Point<2> max = box.getMax();

  EXPECT_DOUBLE_EQ(min[0], 0.0);
  EXPECT_DOUBLE_EQ(min[1], 0.0);
  EXPECT_DOUBLE_EQ(max[0], 2.0);
  EXPECT_DOUBLE_EQ(max[1], 4.0);
}

// Each child of [0, 2] x [0, 4] must be a 1 x 2 rectangle.
TEST(ElementTest, SubdivisionGivesFourHalfSizedRectangles) {
  const Element<2> box({Point<2>({0.0, 0.0}), Point<2>({2.0, 0.0}),
                        Point<2>({0.0, 4.0}), Point<2>({2.0, 4.0})});

  const std::vector<Element<2>> children = box.subdivideElement();

  ASSERT_EQ(children.size(), 4u);
  for (const auto& child : children) {
    const Point<2> min = child.getMin();
    const Point<2> max = child.getMax();
    EXPECT_DOUBLE_EQ(max[0] - min[0], 1.0);
    EXPECT_DOUBLE_EQ(max[1] - min[1], 2.0);
  }
}

// An element must have exactly 2^DIM vertices.
TEST(ElementTest, ConstructorThrowsWithWrongNumberOfVertices) {
  const std::vector<Point<2>> three_points = {Point<2>({0.0, 0.0}), Point<2>({1.0, 0.0}), Point<2>({0.0, 1.0})};

  EXPECT_THROW(Element<2>{three_points}, std::invalid_argument);
}