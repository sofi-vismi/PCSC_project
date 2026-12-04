/*#ifndef __POINT__HH__
#define __POINT__HH__

#include <array>
#include <cstddef>

template <std::size_t T>
using Point = std::array<double, T>;

#endif // __POINT__HH__

 Another option*/

#ifndef __POINT__HH__
#define __POINT__HH__

#include <array>
#include <cstddef>
#include <stdexcept>
/**
 * The single point, we have coordinates
 * DIM is dimension
 */


template <std::size_t DIM>
class Point {
public:

    Point() = default;

    Point(const std::array<double, DIM>& coordinates)
        : mCoordinates(coordinates) {}

    ~Point() = default;

    const std::array<double, DIM>& GetCoor() const {
        return mCoordinates;
    }

    double& operator[](std::size_t i) {
        return mCoordinates[i];
    }

    const double& operator[](std::size_t i) const {
        return mCoordinates[i];
    }

    Point<DIM> operator+(const Point<DIM>& other) const {
        std::array<double, DIM> result{};

        for (std::size_t i = 0; i < DIM; ++i)
            result[i] = mCoordinates[i] + other[i];

        return Point<DIM>(result);
    }

    Point<DIM> operator*(double a) const {
        std::array<double, DIM> result{};

        for (std::size_t i = 0; i < DIM; ++i)
            result[i] = a * mCoordinates[i];

        return Point<DIM>(result);
    }

    Point<DIM>& getPoint() const{
        return mCoordinates;
    }

private:
    std::array<double, DIM> mCoordinates{};
};

#endif // __POINT__HH_