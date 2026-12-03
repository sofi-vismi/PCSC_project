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

template <std::size_t T>
class Point {

public:

    // Constructors
    Point() = default;

    Point(const std::array<double, T>& coordinates)
        : mCoordinates(coordinates) , mWeigth(0){}

    // Get associated Weitgh
    double GetWeigth() {
        return mWeigth;}

    // Set associated Weigth
    void SetWeigth(double w) { 
        mWeigth = w; 
        return;
    }

    // Access operators
    double& operator[](std::size_t i) {
        return mCoordinates[i];
    }

    const double& operator[](std::size_t i) const {
        return mCoordinates[i];
    }

    // Addition
    Point<T> operator+(const Point<T>& other) const {
        Point<T> result;

        for (std::size_t i = 0; i < T; ++i)
            result[i] = mCoordinates[i] + other[i];

        return result;
    }

    // Mltiplication by scalar
    Point<T> operator*(double a) const {
        Point<T> result;

        for (std::size_t i = 0; i < T; ++i)
            result[i] = mCoordinates[i] * a;

        return result;
    }

private:

    std::array<double, T> mCoordinates{};
    double mWeigth = 1.0;

};

#endif*/