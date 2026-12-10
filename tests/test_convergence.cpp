/** Validation: exactness of each rule and convergence of the error. */
#include <gtest/gtest.h>

#include <array>
#include <cmath>
#include <cstddef>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "axisFactory.hpp"
#include "solver.hpp"

// Whole chain as in main.cpp, identity mapping, same rule on every axis.
template <std::size_t DIM>
double integrate(const std::string& function, const std::string& domain,
                 const std::vector<double>& box, const std::vector<std::size_t>& cells,
                 std::size_t depth, Method method, const std::string& identity) {
    std::array<std::unique_ptr<QuadAxis>, DIM> axis_objects;
    for (auto& axis : axis_objects) {
        axis = createAxis(method);
    }
    const auto axes = makeAxisReferences(axis_objects, std::make_index_sequence<DIM>{});
    const Function<DIM> fun(function);
    const Domain<DIM> dom(domain, box, cells);
    const Geometry<DIM> geometry(dom, depth);
    const QuadMethod<DIM> quad_method(axes);
    const Mapping<DIM> mapping(identity, "1");
    const Problem<DIM> problem(geometry, quad_method, mapping);
    return Solver<DIM>(fun, problem).solve();
}

const std::string kSquare = "0 <= x <= 1, 0 <= y <= 1";

// Each rule is exact on the polynomials of its degree.
TEST(ConvergenceTest, MidpointAndTrapezoidExactOnLinear) {
    EXPECT_NEAR(integrate<2>("x + y", kSquare, {0, 1, 0, 1}, {1, 1}, 0, Method::Midpoint, "x, y"), 1.0, 1e-12);
    EXPECT_NEAR(integrate<2>("x + y", kSquare, {0, 1, 0, 1}, {1, 1}, 0, Method::Trapezoid, "x, y"), 1.0, 1e-12);
}

TEST(ConvergenceTest, CavalieriExactOnCubic) {
    EXPECT_NEAR(integrate<2>("x^3 * y^2", kSquare, {0, 1, 0, 1}, {1, 1}, 0, Method::Cavalieri, "x, y"),
                1.0 / 12.0, 1e-12);
}

// Midpoint is of order 2: 4 times more cells per direction, error divided by 16.
TEST(ConvergenceTest, MidpointIsSecondOrderOnGrid) {
    const double exact = 1.0 / 3.0;
    const double error_4 = std::abs(integrate<2>("x^2", kSquare, {0, 1, 0, 1}, {4, 4}, 0, Method::Midpoint, "x, y") - exact);
    const double error_16 = std::abs(integrate<2>("x^2", kSquare, {0, 1, 0, 1}, {16, 16}, 0, Method::Midpoint, "x, y") - exact);
    EXPECT_NEAR(error_4 / error_16, 16.0, 1e-6);
}
// Trapezoid is of order 2: 4 times more cells per direction, error divided by 16.
TEST(ConvergenceTest, TrapezoidIsSecondOrderOnGrid) {
    const double exact = 1.0 / 3.0;
    const double error_4 = std::abs(integrate<2>("x^2", kSquare, {0, 1, 0, 1}, {4, 4}, 0, Method::Trapezoid, "x, y") - exact);
    const double error_16 = std::abs(integrate<2>("x^2", kSquare, {0, 1, 0, 1}, {16, 16}, 0, Method::Trapezoid, "x, y") - exact);
    EXPECT_NEAR(error_4 / error_16, 16.0, 1e-6);
}

// Cavalieri is of order 4: 4 times more cells per direction, error divided by 256.
TEST(ConvergenceTest, CavalieriIsFourthOrderOnGrid) {
    const double exact = 1.0 / 5.0;
    const double error_4 = std::abs(integrate<2>("x^4", kSquare, {0, 1, 0, 1}, {4, 4}, 0, Method::Cavalieri, "x, y") - exact);
    const double error_16 = std::abs(integrate<2>("x^4", kSquare, {0, 1, 0, 1}, {16, 16}, 0, Method::Cavalieri, "x, y") - exact);
    EXPECT_NEAR(error_4 / error_16, 256.0, 1e-3);
}

// Curved boundary: the error decreases with depth and the area tends to pi.
TEST(ConvergenceTest, DiskAreaConvergesWithDepth) {
    const std::string disk = "x^2 + y^2 <= 1";
    double previous_error = 1.0;
    for (std::size_t depth : {2, 4, 6, 8}) {
        const double error = std::abs(integrate<2>("1", disk, {-1, 1, -1, 1}, {8, 8}, depth, Method::Midpoint, "x, y") - M_PI);
        EXPECT_LT(error, previous_error);
        previous_error = error;
    }
    EXPECT_LT(previous_error, 2e-3);
}

// Straight but oblique boundary: the boundary error is of order h, halved at each level.
TEST(ConvergenceTest, TriangleBoundaryErrorIsFirstOrder) {
    const std::string triangle = "0 <= x <= 1, 0 <= y <= x";
    const double error_4 = integrate<2>("1", triangle, {0, 1, 0, 1}, {4, 4}, 4, Method::Midpoint, "x, y") - 0.5;
    const double error_6 = integrate<2>("1", triangle, {0, 1, 0, 1}, {4, 4}, 6, Method::Midpoint, "x, y") - 0.5;
    EXPECT_NEAR(error_4 / error_6, 4.0, 1e-9);
}

// The same chain works in 1D and 3D.
TEST(ConvergenceTest, WorksInOneAndThreeDimensions) {
    EXPECT_NEAR(integrate<1>("x^2", "0 <= x <= 2", {0, 2}, {4}, 0, Method::Cavalieri, "x"), 8.0 / 3.0, 1e-12);
    EXPECT_NEAR(integrate<3>("x*y*z", "0 <= x <= 1, 0 <= y <= 1, 0 <= z <= 1", {0, 1, 0, 1, 0, 1},
                             {2, 2, 2}, 0, Method::Midpoint, "x, y, z"), 0.125, 1e-12);
}
