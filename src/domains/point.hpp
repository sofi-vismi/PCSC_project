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
 * The single point, we have coordinates adn an associated weigth
 * DIM is dimension
 */


template <std::size_t DIM>
class Point {

public:

    // Constructors
    Point() = default;

    Point(const std::array<double, DIM>& coordinates)
        : mCoordinates(coordinates) , mWeigth(0){}

    // Get associated Weitgh
    double GetWeigth() const{
        return mWeigth;}

    // Set associated Weigth
    void SetWeigth(double w) { 
        mWeigth = w; 
        return;
    }

    // Get coordinates
    const std::array<double, DIM>& GetCoor() const{
        return mCoordinates;
    }

    // Access operators
    double& operator[](std::size_t i) {
        return mCoordinates[i];
    }

    const double& operator[](std::size_t i) const {
        return mCoordinates[i];
    }

    // Addition
    Point<DIM> operator+(const Point<DIM>& other) const {
        Point<DIM> result;

        for (std::size_t i = 0; i < DIM; ++i)
            result[i] = mCoordinates[i] + other[i];

        return result;
    }

    // Mltiplication by scalar
    Point<DIM> operator*(double a) const {
        Point<DIM> result;

        for (std::size_t i = 0; i < DIM; ++i)
            result[i] = mCoordinates[i] * a;

        return result;
    }

private:

    std::array<double, DIM> mCoordinates{};
    double mWeigth = 1.0;

};

#endif*/