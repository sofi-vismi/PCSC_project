
#ifndef __POINT__HH__
#define __POINT__HH__

#include <array>
#include <cstddef>
#include <algorithm>
#include <functional>

/**
 * @brief Represents a point in a DIM-dimensional space.
 *
 * The coordinates of the point are stored in a fixed-size array
 * of doubles.
 *
 * @tparam DIM Dimension of the space.
 */
template <std::size_t DIM>
class Point {
public:

    /**
     * @brief Default constructor.
     *
     * Initializes all coordinates to zero.
     */
    Point() = default;

    /**
     * @brief Constructs a point from an array of coordinates.
     *
     * @param coordinates Array containing the point coordinates.
     */
    Point(const std::array<double, DIM>& coordinates)
        : mCoordinates(coordinates) {}

    /**
     * @brief Default destructor.
     */
    ~Point() = default;

    /**
     * @brief Returns the coordinates of the point.
     *
     * @return Constant reference to the coordinate array.
     */
    const std::array<double, DIM>& getCoordinates() const {
        return mCoordinates;
    }

    /**
     * @brief Provides access to a coordinate.
     *
     * @param i Index of the coordinate.
     * @return Reference to the selected coordinate.
     */
    double& operator[](std::size_t i) {
        return mCoordinates[i];
    }

    /**
     * @brief Provides read-only access to a coordinate.
     *
     * @param i Index of the coordinate.
     * @return Constant reference to the selected coordinate.
     */
    const double& operator[](std::size_t i) const {
        return mCoordinates[i];
    }

    /**
     * @brief Adds two points component-wise.
     *
     * @param other Point to be added.
     * @return A new point containing the sum of the coordinates.
     */
    Point<DIM> operator+(const Point<DIM>& other) const {
        std::array<double, DIM> result{};

        for (std::size_t i = 0; i < DIM; ++i) {
            result[i] = mCoordinates[i] + other[i];
        }

        return Point<DIM>(result);
    }

    /**
     * @brief Multiplies the point by a scalar.
     *
     * @param scalar Scalar multiplier.
     * @return A new point with all coordinates multiplied by scalar.
     */
    Point<DIM> operator*(double scalar) const {
        std::array<double, DIM> result{};

        for (std::size_t i = 0; i < DIM; ++i) {
            result[i] = scalar * mCoordinates[i];
        }

        return Point<DIM>(result);
    }

private:

    /// Coordinates of the point.
    std::array<double, DIM> mCoordinates{};
};

#endif // __POINT__HH__
