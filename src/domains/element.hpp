
#ifndef __ELEMENT__HH__
#define __ELEMENT__HH__

#include <vector>
#include <array>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <cassert>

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
     * 
     * @pre The vertices form an axis-aligned box.
     * 
     * @throws std::invalid_argument If points.size() != 2^DIM.
     */
    Element(const std::vector<Point<DIM>>& points)
        : mPoints(points) {

            if (points.size() != (1 << DIM))
                throw std::invalid_argument("Element must have 2^DIM points.");
        }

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
        
        const std::size_t length = std::size_t{1} << DIM;

        if (mPoints.size ()!= length) {
            throw std::logic_error("Not well formed elements.");
        }

        std::vector<std::vector<Point<DIM>>> res(length);
        Point<DIM> midpoint;

        for (std::size_t k = 0; k < length; k++){
            res[k].push_back(mPoints[k]);
            for (std::size_t i = k +1; i < length; i++ ){
                midpoint = (mPoints[k] + mPoints[i]) * 0.5;
                res[k].push_back(midpoint);
                res[i].push_back(midpoint);
            }
        }

        std::vector<Element<DIM>> subElems(length);
        for (std::size_t k = 0; k < length; k++){
            subElems[k] = res[k];
        }

        return subElems;
    }

    /**
     * @brief Default destructor.
     */
    ~Element() = default;

private:

    /// Vertices defining the element (2^DIM points).
    std::vector<Point<DIM>> mPoints{};
};

#endif // __ELEMENT__HH__
