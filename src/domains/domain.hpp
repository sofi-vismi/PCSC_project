#ifndef DOMAIN_HPP
#define DOMAIN_HPP

#include <cstddef>
#include <functional>
#include <string>
#include <vector>

#include "element.hpp"
#include "integrationError.hpp"
#include "expressionParser.hpp"
#include "point.hpp"

/**
 * @brief Error raised for an invalid bounding box.
 *
 * Carries a human-readable message, available through what().
 */
class DomainError : public IntegrationError {
    public:
        using IntegrationError::IntegrationError;
};

/**
 * @brief Integration domain in a DIM-dimensional space.
 *
 * The domain is described by two things:
 * - a system of inequalities, e.g. `x^2 + y^2 <= 1`, which tells whether a
 *   point belongs to the domain;
 * - a list of starting elements that together cover the whole domain.
 *   Geometry starts its recursive subdivision from each of them.
 *   Today the list holds one element, the bounding box; a domain made of
 *   several elements only needs more elements in this list.
 *
 * @tparam DIM Dimension of the space.
 */
template <std::size_t DIM>
class Domain {
public:

    /**
     * @brief Builds the domain from its inequalities and its bounding box.
     *
     * @param domainExpression Inequalities, e.g. `0 <= x <= 1, 0 <= y <= x`.
     * @param box Bounding box `xmin xmax ymin ymax ...` (2*DIM numbers).
     *
     * @throws mp::ParseError If the inequalities are invalid.
     * @throws DomainError If the box does not have 2*DIM numbers
     *         or if a minimum is not smaller than its maximum.
     */
    Domain(const std::string& domainExpression, const std::vector<double>& box)
        : mIsInside(mp::ExpressionParser<DIM>().template Parse<mp::InequalitiesKind>(domainExpression)),
          mDomain{buildBox(box)} {}

    /**
     * @brief Returns the number of starting elements.
     *
     * @return Number of elements.
     */
    std::size_t getNumOfElement() const {
        return mDomain.size();
    }

    /**
     * @brief Returns the starting elements, which cover the whole domain.
     *
     * @return Constant reference to the vector of elements.
     */
    const std::vector<Element<DIM>>& getDomain() const {
        return mDomain;
    }

    /**
     * @brief Checks whether a point belongs to the domain.
     *
     * @param point Point to be checked.
     * @return True if every inequality holds at the point.
     */
    bool isInside(const Point<DIM>& point) const {
        return mIsInside(point);
    }

private:

    /**
     * @brief Builds the 2^DIM vertices of the bounding box.
     *
     * Bit i of the vertex index chooses the minimum (0) or the maximum (1)
     * along axis i.
     *
     * @param box Bounding box `xmin xmax ymin ymax ...`.
     * @return The box as an Element.
     */
    static Element<DIM> buildBox(const std::vector<double>& box) {

        if (box.size() != 2 * DIM) {
            throw DomainError("The bounding box needs " + std::to_string(2 * DIM) + " numbers.");
        }

        for (std::size_t i = 0; i < DIM; ++i) {
            if (!(box[2 * i] < box[2 * i + 1])) {
                throw DomainError("Each minimum of the bounding box must be smaller than its maximum.");
            }
        }

        const std::size_t num_vertices = std::size_t{1} << DIM;
        std::vector<Point<DIM>> vertices(num_vertices);

        for (std::size_t k = 0; k < num_vertices; ++k) {
            for (std::size_t i = 0; i < DIM; ++i) {
                vertices[k][i] = box[2 * i + ((k >> i) & 1)];
            }
        }

        return Element<DIM>(vertices);
    }

    /// True where every inequality of the domain holds.
    std::function<bool(const Point<DIM>&)> mIsInside;

    /// Starting elements covering the whole domain (today: the bounding box only).
    std::vector<Element<DIM>> mDomain;
};

#endif // DOMAIN_HPP
