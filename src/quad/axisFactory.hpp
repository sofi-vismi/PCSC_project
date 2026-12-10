/**
 * @file axisFactory.hpp
 * @brief Creates the one-dimensional quadrature rules chosen in a Config.
 */
#ifndef AXIS_FACTORY_HPP
#define AXIS_FACTORY_HPP

#include <array>
#include <cstddef>
#include <functional>
#include <memory>
#include <stdexcept>
#include <utility>

#include "config.hpp"
#include "quadAxis.hpp"
#include "midpoint.hpp"
#include "cavalieri.hpp"
#include "trapezoid.hpp"

/**
 * @brief Creates the selected one-dimensional quadrature rule.
 * @param method Quadrature rule to create.
 * @return The rule, owned by the caller.
 * @throw std::invalid_argument If @p method is not a known value.
 */
inline std::unique_ptr<QuadAxis> createAxis(Method method) {
    switch (method) {
        case Method::Midpoint:  return std::make_unique<Midpoint>();
        case Method::Trapezoid: return std::make_unique<Trapezoid>();
        case Method::Cavalieri: return std::make_unique<Cavalieri>();
    }
    throw std::invalid_argument("Unknown quadrature method.");
}

/**
 * @brief Builds an array of references to the quadrature axes.
 * @tparam DIM Number of axes.
 * @tparam I Indices 0, ..., DIM-1, deduced from the index sequence.
 * @param axes The quadrature rules, one per direction.
 * @return An array of `const` references, one per axis.
 * @pre @p axes must outlive the returned references.
 */
template <std::size_t DIM, std::size_t... I>
auto makeAxisReferences(
    const std::array<std::unique_ptr<QuadAxis>, DIM>& axes,
    std::index_sequence<I...>
) {
    return std::array<std::reference_wrapper<const QuadAxis>, DIM>{
        std::cref(*axes[I])...
    };
}

#endif // AXIS_FACTORY_HPP
