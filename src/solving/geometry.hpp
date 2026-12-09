
#ifndef GEOMETRY_HPP
#define GEOMETRY_HPP

#include <vector>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <cassert>

#include "config.hpp"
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
     * @brief Builds the geometry of a domain, refining its boundary elements.
     *
     * @param domain Domain to be discretised (referenced, must outlive the Geometry).
     * @param depth Maximum number of subdivisions of a boundary element.
     *
     * @throws std::invalid_argument If depth is larger than Config::kMaxDepth.
     */
    explicit Geometry(const Domain<DIM>& domain, std::size_t depth = Config::kDefaultDepth)
        : mDomain(domain), mLastLevel(depth) {
        if (depth > Config::kMaxDepth) {
            throw std::invalid_argument("Recursive depth too large: the maximum is "
                                        + std::to_string(Config::kMaxDepth) + ".");
        }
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

private:
    /**
     * @brief Builds the geometry through recursive subdivision.
     *
     * Starts the recursive construction from the elements of the initial domain.
     */
    void assembleGeom() {

        for (const auto& elem : mDomain.getDomain()) {
            geomRecursive(0, elem);
        }
    }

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
    const Domain<DIM>& mDomain;

    /// Maximum recursion depth.
    std::size_t mLastLevel;

    /// Collection of accepted elements defining the geometry.
    std::vector<Element<DIM>> mGeom{};
};

#endif // GEOMETRY_HPP
