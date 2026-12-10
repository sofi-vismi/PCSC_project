#ifndef DOMAIN_HPP
#define DOMAIN_HPP

#include <array>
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
 *   The bounding box is split into a uniform grid of cells, and Geometry
 *   starts its recursive subdivision from each of them.
 *
 * @tparam DIM Dimension of the space.
 */
template <std::size_t DIM>
class Domain {
public:

    /**
     * @brief Builds the domain from its inequalities and a uniform grid on its bounding box.
     *
     * @param domainExpression Inequalities, e.g. `0 <= x <= 1, 0 <= y <= x`.
     * @param box Bounding box `xmin xmax ymin ymax ...` (2*DIM numbers).
     * @param cells Number of cells along each direction (DIM values).
     *        Default: one cell per direction, i.e. the whole box.
     *
     * @throws mp::ParseError If the inequalities are invalid.
     * @throws DomainError If the box does not have 2*DIM numbers,
     *         if a minimum is not smaller than its maximum, if cells does not
     *         have DIM values or if one of them is 0.
     */
    Domain(const std::string& domainExpression,
           const std::vector<double>& box,
           const std::vector<std::size_t>& cells = std::vector<std::size_t>(DIM, 1))
        : mIsInside(mp::ExpressionParser<DIM>().template parse<mp::InequalitiesKind>(domainExpression)),
          mDomain(buildGrid(box, cells)) {}

    /**
     * @brief Returns the number of starting elements.
     * @brief Returns the number of starting elements.
     *
     * @return Number of elements.
     */
    std::size_t getNumOfElement() const {
        return mDomain.size();
    }

    /**
     * @brief Returns the starting elements, which cover the whole domain.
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
     * @return True if every inequality holds at the point.
     */
    bool isInside(const Point<DIM>& point) const {
        return mIsInside(point);
        return mIsInside(point);
    }

private:

    /**
     * @brief Splits the bounding box into a uniform grid of elements.
     *
     * The grid has cells[0] * cells[1] * ... * cells[DIM-1] elements.
     * Cell number c is written in a mixed base (cells[0], cells[1], ...) to get
     * its index j[i] along each direction. Vertex k of that cell takes, along
     * direction i, the lower (bit i of k = 0) or upper (bit i of k = 1) grid line.
     *
     * @param box Bounding box `xmin xmax ymin ymax ...`.
     * @param cells Number of cells along each direction.
     * @return The elements of the grid.
     */
    static std::vector<Element<DIM>> buildGrid(const std::vector<double>& box,
                                               const std::vector<std::size_t>& cells) {

        if (box.size() != 2 * DIM) {
            throw DomainError("The bounding box needs " + std::to_string(2 * DIM) + " numbers.");
        }
        for (std::size_t i = 0; i < DIM; ++i) {
            if (!(box[2 * i] < box[2 * i + 1])) {
                throw DomainError("Each minimum of the bounding box must be smaller than its maximum.");
            }
        }
        if (cells.size() != DIM) {
            throw DomainError("The grid needs " + std::to_string(DIM) + " numbers of cells.");
        }

        std::size_t num_cells = 1;
        for (std::size_t i = 0; i < DIM; ++i) {
            if (cells[i] == 0) {
                throw DomainError("The number of cells must be at least 1 along each direction.");
            }
            // Number of cells in total.
            num_cells *= cells[i];
        }

        // Num of vertices for each point.
        const std::size_t num_vertices = std::size_t{1} << DIM;

        std::vector<Element<DIM>> grid;
        grid.reserve(num_cells);

        for (std::size_t c = 0; c < num_cells; ++c) {

            // For each cell index of the cell along each direction.
            std::array<std::size_t, DIM> j{};
            std::size_t rest = c;
            for (std::size_t i = 0; i < DIM; ++i) {
                j[i] = rest % cells[i];
                rest /= cells[i];
            }

            // Vertices of the cell.
            std::vector<Point<DIM>> vertices(num_vertices);

            // For each vertex of the cell.
            for (std::size_t k = 0; k < num_vertices; ++k) {

                for (std::size_t i = 0; i < DIM; ++i) {
                    // Pace along the i-th dimension(interval length / num of cells).
                    const double h = (box[2 * i + 1] - box[2 * i]) / cells[i];

                    // Index of the point along the axis.
                    // We take the index of the element and we select either rigth or left end of the interval.
                    const std::size_t line = j[i] + ((k >> i) & 1u);

                    // Staring point of the axis plus the offset.
                    vertices[k][i] = box[2 * i] + line * h;
                }
            }

            grid.emplace_back(vertices);
        }

        return grid;
    }

    /// True where every inequality of the domain holds.
    std::function<bool(const Point<DIM>&)> mIsInside;

    /// Starting elements of the grid, covering the whole bounding box.
    std::vector<Element<DIM>> mDomain;
};

#endif // DOMAIN_HPP