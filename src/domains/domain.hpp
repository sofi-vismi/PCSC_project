
#ifndef __DOMAIN__HH__
#define __DOMAIN__HH__

#include <vector>
#include <cstddef>

#include "element.hpp"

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
     * @brief Maps a point from a space to another
     *
     * @param point Point to be transformed.
     * @return A point in the mapped space.
     */
    Point<DIM> mapPoint(const std::array<double, DIM>& x) const{
        Point<DIM> res;
        for(std::size_t i = 0; i < DIM; i++)
            res[i] = (mMapping[i]).evaluate(x);

        return res;
    }

    /**
     * @brief Evaluates the Determinant of the jacobian in a given Point.
     *
     * @param point Point where to evaluate.
     * @return The absolute value of determinant of the jacobian at the point.
     */
    double jacobianDeterminant(const std::array<double, DIM>& x) const{
        return std::abs(mJacobianDeterminant.evaluate(x);
    }

    /**
     * @brief Parses the domain definition from a string.
     *
     * @param domainExpression String describing the computational domain.
     */
    void parseFromString(const std::string& domainExpression){
        
    };

    /**
     * @brief Parses the mapping definition from a string.
     *
     * @param mappingExpression String describing the mapping from the original
     *                          domain to the transformed domain.
     */
    void parseMappingFromString(const std::string& mappingExpression){

    };

    /**
     * @brief Parses the Jacobian determinant from a string.
     *
     * @param jacobianExpression String describing the absolute value of the
     *                           Jacobian determinant of the mapping.
     */
    void parseJacobianFromString(const std::string& jacobianExpression){

    };

    /**
     * @brief Default destructor.
     */
    ~Domain() = default;

protected:

    /// Collection of elements defining the domain.
    std::vector<Element<DIM>> mDomain;

    /// An array of functions to map a point into a set space.
    std::array<Function<DIM>, DIM> mMapping;

    /// A function to evaluate the determinat of the jacobian.
    Function<DIM> mJacobianDeterminant;
};

#endif // __DOMAIN__HH__
