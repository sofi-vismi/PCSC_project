#include <cmath>
#include <cstddef>

#include <gtest/gtest.h>

#include "cavalieri.hpp"
#include "midpoint.hpp"
#include "trapezoid.hpp"

namespace {

// Apply 1D rule to f over [-1, 1]: sum w_i * f(x_i).
template <typename F>
double integrate(const QuadAxis& rule, F f) {
  const auto& points = rule.getPoints();
  const auto& weights = rule.getWeights();
  double sum = 0.0;
  for (std::size_t i = 0; i < points.size(); ++i) {
    sum += weights[i] * f(points[i]);
  }
  return sum;
}

}  // namespace

// Check the weigths add up to the volume ∫ 1
TEST(QuadAxisTest, WeightsSumToIntervalLength) {
  auto one = [](double) { return 1.0; };
  EXPECT_DOUBLE_EQ(integrate(Midpoint(), one), 2.0);
  EXPECT_DOUBLE_EQ(integrate(Trapezoid(), one), 2.0);
  EXPECT_DOUBLE_EQ(integrate(Cavalieri(), one), 2.0);
}

// Check midpoint integrates linear exactly
TEST(MidpointTest, IntegratesLinearExactly) {
  // ∫ (3x + 1) dx over [-1, 1] = 2
  auto f = [](double x) { return 3.0 * x + 1.0; };
  EXPECT_DOUBLE_EQ(integrate(Midpoint(), f), 2.0);
}

// Check trapezoid does not integrate quadratic exactly
TEST(TrapezoidTest, DoesNotIntegrateQuadraticExactly) {
  // ∫ x^2 = 2/3, trapezoid gives 2
  auto f = [](double x) { return x * x; };
  EXPECT_GT(std::abs(integrate(Trapezoid(), f) - 2.0 / 3.0), 1e-3);
}

// Check Cavalieri integrates cubic exactly
TEST(CavalieriTest, IntegratesCubicExactly) {
  // ∫ (x^3 + x^2) = 0 + 2/3
  auto f = [](double x) { return x * x * x + x * x; };
  EXPECT_DOUBLE_EQ(integrate(Cavalieri(), f), 2.0 / 3.0);
}

// Check cavalieri does not integrate 4 degree exactly
TEST(CavalieriTest, DoesNotIntegrateQuarticExactly) {
  // ∫ x^4 = 2/5, Cavalieri gives 2/3
  auto f = [](double x) { return x * x * x * x; };
  EXPECT_GT(std::abs(integrate(Cavalieri(), f) - 0.4), 1e-3);
}