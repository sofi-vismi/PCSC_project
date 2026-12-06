#include <cstdio>
#include "ExpressionParser.hh"
using namespace mp;
static int fails = 0;
#define CHECK(c) do { if(!(c)) { std::printf("FAIL line %d: %s\n", __LINE__, #c); ++fails; } } while(0)
static bool near(double a, double b){ return std::fabs(a-b) < 1e-12; }
template<class F> bool throws(F f){ try { f(); } catch (const ParseError& e) { std::printf("   (ok error: %s)\n", e.what()); return true; } return false; }

int main() {
    ExpressionParser<1> p1; ExpressionParser<2> p2; ExpressionParser<3> p3;
    // functions
    auto f = p2.parse<Function>("x^2 + 4*x*y - 2*y + 3 + cos(x*y)");
    CHECK(near(f(Point<2>({1.5, 0.5})), 2.25+3-1+3+std::cos(0.75)));
    // conventions
    CHECK(near(p1.parse<Function>("-x^2")(Point<1>({3})), -9));
    CHECK(near(p1.parse<Function>("2^3^x")(Point<1>({2})), 512));
    CHECK(near(p1.parse<Function>("log(x)")(Point<1>({std::exp(1.0)})), 1));
    CHECK(near(p1.parse<Function>("sin(pi/3)+exp(1)-e+sign(x)")(Point<1>({-4})), std::sin(M_PI/3)-1));
    // fixed variables: x->0, y->1, z->2
    CHECK(near(p2.parse<Function>("y - 10*x")(Point<2>({1, 2})), -8));
    CHECK(near(p3.parse<Function>("z")(Point<3>({7,8,9})), 9));
    CHECK(near(p3.parse<Function>("y")(Point<3>({7,8,9})), 8));   // no longer coordinate 0
    // inequalities
    auto q = p2.parse<Inequalities>("0<x<1, x/2<y<2");
    CHECK(q(Point<2>({0.5, 1.0})));  CHECK(!q(Point<2>({0.5, 0.2}))); CHECK(!q(Point<2>({1.5, 1.0})));
    CHECK(!q(Point<2>({0.0, 1.0})));
    auto r = p3.parse<Inequalities>("x<3");
    CHECK(r(Point<3>({2, 100, -100}))); CHECK(!r(Point<3>({3, 0, 0})));
    auto s = p2.parse<Inequalities>("0 <= x^2+y <= cos(pi/3)");
    CHECK(s(Point<2>({0.5, 0.0}))); CHECK(!s(Point<2>({1, 0})));
    CHECK(!p1.parse<Inequalities>("log(x) > 0")(Point<1>({-1})));   // NaN -> false
    auto u = p1.parse<Inequalities>("atan2(x,1) >= 0, x<=1e1"); CHECK(u(Point<1>({10})) && !u(Point<1>({11})));
    // errors
    CHECK(throws([&]{ p2.parse<Function>("xy"); }));
    CHECK(throws([&]{ p2.parse<Function>("sin x"); }));
    CHECK(throws([&]{ p2.parse<Function>("2x"); }));
    CHECK(throws([&]{ p2.parse<Function>("x+z"); }));            // z with Dim 2
    CHECK(throws([&]{ p2.parse<Function>("a+x"); }));
    CHECK(throws([&]{ p2.parse<Function>("x,y"); }));
    CHECK(throws([&]{ p2.parse<Function>("x<1"); }));
    CHECK(throws([&]{ p2.parse<Function>("(x+1"); }));
    CHECK(throws([&]{ p2.parse<Inequalities>("x+1"); }));
    CHECK(throws([&]{ p2.parse<Inequalities>("x<"); }));
    CHECK(throws([&]{ p2.parse<Inequalities>("x=1"); }));
    CHECK(throws([&]{ p2.parse<Inequalities>("0<x<1,,y<2"); }));
    CHECK(throws([&]{ p2.parse<Inequalities>("x<1)"); }));
    std::printf(fails ? "%d FAILURES\n" : "all tests passed\n", fails);
    return fails != 0;
}