
#ifndef __GEOMETRY__HH__
#define __GEOMETRY__HH__

#include <vector>
#include <cstddef>
#include <stdexcept>
#include <cassert>

#include "domain.hpp"
#include "element.hpp"

/**
 * @brief Builds a computational geometry by recursively subdividing a domain.
 *
 * Geometry starts from the elements defining the initial domain.
 * Each element is classified according to the number of its vertices
 * lying inside the domain.
 *
 * - If all vertices are outside, the element is discarded.
 * - If all vertices are inside, the element is accepted.
 * - If only some vertices are inside, the element is subdivided.
 *
 * When the maximum recursion depth is reached, partially contained
 * elements are accepted if at least half of their vertices are inside.
 *
 * @tparam DIM Dimension of the space.
 */
template <std::size_t DIM>
class Geometry {
public:

    /**
     * @brief Constructs the geometry from an initial domain.
     *
     * @param domain Initial computational domain.
     */
    Geometry(const Domain<DIM>& domain)
        : mDomain(domain) {
        assembleGeom();
    }

    /**
     * @brief Returns the elements defining the computed geometry.
     *
     * @return Constant reference to the geometry elements.
     */
    const std::vector<Element<DIM>>& getGeometry() const {
        return mGeom;
    }

    /**
     * @brief Builds the geometry through recursive subdivision.
     *
     * Clears the previous geometry and starts the recursive
     * construction from the elements of the initial domain.
     */
    void assembleGeom() {

        mGeom.clear();

        for (const auto& elem : mDomain.getDomain()) {
            geomRecursive(0, elem);
        }
    }

    /**
     * @brief Sets the maximum recursion depth.
     *
     * The geometry is automatically rebuilt using the new depth.
     *
     * @param depth Maximum recursion depth.
     */
    void setRecursiveDepth(std::size_t depth) {
        // Check whether the depth is resonable
        if (depth > 25)
            throw std::invalid_argument("Recursive depth too large.");
        mLastLevel = depth;

        // Assemble the geometry
        assembleGeom();
    }

private:

    /**
     * @brief Recursively classifies and subdivides an element.
     *
     * The classification is based on the number of vertices
     * belonging to the initial domain.
     *
     * @param level Current recursion level.
     * @param elem Element currently being examined.
     */
    void geomRecursive(std::size_t level, const Element<DIM>& elem) {

        std::size_t flag = 0;

        // Count the vertices lying inside the domain.
        for (const auto& point : elem.getPoints()) {
            if (mDomain.isInside(point)) {
                ++flag;
            }
        }

        const std::size_t numVertices = std::size_t{1} << DIM;

        // Discard elements completely outside the domain.
        if (flag == 0) {
            return;
        }

        // Accept elements completely inside the domain.
        if (flag == numVertices) {
            mGeom.push_back(elem);
            return;
        }

        // Handle partially contained elements at maximum depth.
        if (level >= mLastLevel) {

            if (flag >= numVertices / 2) {
                mGeom.push_back(elem);
            }

            return;
        }

        // Subdivide the element into smaller elements.
        const std::vector<Element<DIM>> subElements =
            elem.subdivideElement();

        // Recursively examine each sub-element.
        for (const auto& subElem : subElements) {
            geomRecursive(level + 1, subElem);
        }
    }

    /// Initial domain used to construct the geometry.
    Domain<DIM> mDomain;

    /// Maximum recursion depth.
    std::size_t mLastLevel = 5;

    /// Collection of accepted elements defining the geometry.
    std::vector<Element<DIM>> mGeom{};
};

#endif // __GEOMETRY__HH__
