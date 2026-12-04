
#ifndef __ELEMENT__HH__
#define __ELEMENT__HH__

#include <vector>
#include <array>
#include <cstddef>
#include <limits>
#include <stdexcept>

#include "point.hpp"

/**
 * @brief Represents a geometric element in a DIM-dimensional space.
 *
 * An element is defined by its 2^DIM vertices.
 *
 * The element can be subdivided into 2^DIM sub-elements.
 * Each sub-element is itself an Element and can be integrated
 * using a simple quadrature method.
 *
 * @tparam DIM Dimension of the space.
 */
template <std::size_t DIM>
class Element {
public:

    /// Minimum and maximum possible values for a coordinate.
    static constexpr double MIN = std::numeric_limits<double>::lowest();
    static constexpr double MAX = std::numeric_limits<double>::max();

    /**
     * @brief Default constructor.
     */
    Element() = default;

    /**
     * @brief Constructs an element from its vertices.
     *
     * @param points Vector containing the vertices of the element.
     */
    Element(const std::vector<Point<DIM>>& points)
        : mPoints(points) {}

    /**
     * @brief Returns the vertices defining the element.
     *
     * @return Constant reference to the vector of vertices.
     */
    const std::vector<Point<DIM>>& getPoints() const {
        return mPoints;
    }

    /**
     * @brief Returns the minimum coordinate along each dimension.
     *
     * @return Point containing the minimum coordinate values.
     */
    Point<DIM> getMin() const {

        if (mPoints.empty()) {
            throw std::logic_error("Cannot compute minimum of an empty element.");
        }

        Point<DIM> min;

        for (std::size_t i = 0; i < DIM; ++i) {
            min[i] = MAX;

            for (const auto& p : mPoints) {
                if (p[i] < min[i]) {
                    min[i] = p[i];
                }
            }
        }

        return min;
    }

    /**
     * @brief Returns the maximum coordinate along each dimension.
     *
     * @return Point containing the maximum coordinate values.
     */
    Point<DIM> getMax() const {

        if (mPoints.empty()) {
            throw std::logic_error("Cannot compute maximum of an empty element.");
        }

        Point<DIM> max;

        for (std::size_t i = 0; i < DIM; ++i) {
            max[i] = MIN;

            for (const auto& p : mPoints) {
                if (p[i] > max[i]) {
                    max[i] = p[i];
                }
            }
        }

        return max;
    }

    /**
     * @brief Subdivides the element into 2^DIM sub-elements.
     *
     * The element is assumed to be an axis-aligned hyperrectangle.
     * Each dimension is divided at its midpoint, producing
     * 2^DIM smaller hyperrectangles.
     *
     * @return Vector containing the resulting sub-elements.
     */
    std::vector<Element<DIM>> subdivideElement() const {

        if (mPoints.empty()) {
            throw std::logic_error("Cannot subdivide an empty element.");
        }

        static_assert(
            DIM < std::numeric_limits<std::size_t>::digits,
            "Dimension is too large for subdivision."
        );

        Point<DIM> min = getMin();
        Point<DIM> max = getMax();

        std::size_t numCorners = std::size_t{1} << DIM;

        // Compute the midpoint along each dimension.
        Point<DIM> midpoint;

        for (std::size_t i = 0; i < DIM; ++i) {
            midpoint[i] = (min[i] + max[i]) / 2.0;
        }

        std::vector<Element<DIM>> subElements;
        subElements.reserve(numCorners);

        // Generate all 2^DIM sub-elements.
        for (std::size_t sub = 0; sub < numCorners; ++sub) {

            std::vector<Point<DIM>> subPoints;
            subPoints.reserve(numCorners);

            // Generate the 2^DIM vertices of each sub-element.
            for (std::size_t corner = 0; corner < numCorners; ++corner) {

                std::array<double, DIM> coordinates{};

                for (std::size_t i = 0; i < DIM; ++i) {

                    bool upper = (sub & (std::size_t{1} << i)) != 0;
                    bool upperCorner = (corner & (std::size_t{1} << i)) != 0;

                    double lowerBound = upper ? midpoint[i] : min[i];
                    double upperBound = upper ? max[i] : midpoint[i];

                    coordinates[i] = upperCorner ? upperBound : lowerBound;
                }

                subPoints.emplace_back(coordinates);
            }

            subElements.emplace_back(subPoints);
        }

        return subElements;
    }

    /**
     * @brief Default destructor.
     */
    ~Element() = default;

private:

    /// Vertices defining the element (2^DIM points).
    std::vector<Point<DIM>> mPoints;
};

#endif // __ELEMENT__HH__
