/** End to end: Function, Domain, Mapping, Geometry, QuadMethod, Problem, Solver. */
#include <gtest/gtest.h>

#include <cmath>
#include <functional>
#include <string>
#include <vector>

#include "midpoint.hpp"
#include "solver.hpp"

// Builds the whole chain as main.cpp does, with Midpoint on both axes.
double integrate(const std::string& function, const std::string& domain, const std::vector<double>& box,
                 const std::string& mapping, const std::string& jacobian) {
    const Midpoint axis;
    const Function<2> fun(function);
    const Domain<2> dom(domain, box);
    const Geometry<2> geometry(dom);
    const QuadMethod<2> quad_method({std::cref(axis), std::cref(axis)});
    const Problem<2> problem(geometry, quad_method, Mapping<2>(mapping, jacobian));
    return Solver<2>(fun, problem).solve();
}

// x*y on the unit square gives 1/4.
TEST(SolverTest, IntegratesOnUnitSquare) {
    const double result = integrate("x*y", "0 <= x <= 1, 0 <= y <= 1", {0.0, 1.0, 0.0, 1.0}, "x, y", "1");
    EXPECT_NEAR(result, 0.25, 1e-10);
}

// Polar coordinates: 1 on the unit disk gives pi.
TEST(SolverTest, IntegratesWithPolarMapping) {
    const double two_pi = 2.0 * M_PI;
    const double result = integrate("1", "0 <= x <= 1, 0 <= y <= 2*pi", {0.0, 1.0, 0.0, two_pi},
                                    "x*cos(y), x*sin(y)", "x");
    EXPECT_NEAR(result, M_PI, 1e-3);
}

// A domain outside the box leaves no evaluation point.
TEST(SolverTest, RejectsEmptyDomain) {
    EXPECT_THROW(integrate("x*y", "x > 5", {0.0, 1.0, 0.0, 1.0}, "x, y", "1"), SolverError);
}

// A function undefined on the domain gives a result that is not finite.
TEST(SolverTest, RejectsNonFiniteIntegral) {
    EXPECT_THROW(integrate("sqrt(x - 2)", "x < 2", {0.0, 1.0, 0.0, 1.0}, "x, y", "1"), SolverError);
}
