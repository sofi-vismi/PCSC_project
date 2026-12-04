
#ifndef __DOMAIN__HH__
#define __DOMAIN__HH__

#include <vector>
#include <cstddef>

#include "element.hpp"
#include "function.hpp"

/**
 * @brief Represents a computational domain in a DIM-dimensional space.
 *
 * A domain is defined as a collection of geometric elements.
 *
 * The class provides access to the elements and basic information
 * about the domain. It can also be extended with methods to determine
 * whether a point belongs to the domain.
 *
 * @tparam DIM Dimension of the space.
 */
template <std::size_t DIM>
class Domain {
public:

    /**
     * @brief Default constructor.
     */
    Domain() = default;

    /**
     * @brief Returns the number of elements in the domain.
     *
     * @return Number of elements.
     */
    std::size_t getNumOfElement() const {
        return mDomain.size();
    }

    /**
     * @brief Returns the collection of elements defining the domain.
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
     * @return True if the point belongs to the domain, false otherwise.
     */
    bool isInside(const Point<DIM>& point) const {
        // TODO: Implement point-in-domain test.
        return false;
    }

    /**
     * @brief Parses the domain definition from a string.
     *
     * @param domainExpression String describing the computational domain.
     */
    void parseFromString(const std::string& domainExpression){
        
    };

    /**
     * @brief Default destructor.
     */
    ~Domain() = default;

protected:

    /// Collection of elements defining the domain.
    std::vector<Element<DIM>> mDomain;

};

#endif // __DOMAIN__HH__
