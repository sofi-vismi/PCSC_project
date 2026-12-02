#ifndef __GRID__HH__
#define __GRID__HH__

#include <vector>
#include <array>
#include <cstddef>
#include "Point.hh"

/* -------------------------------------------------------------------------- */

/**
 * Documentation TODO
 * the takes for each coordinate its minimal and maximal value and the 
 * number of points for each axis 
 * 
 * The grid itself is a vector of points
 * 
 * To access a particular index the function GetIndex maps it over the vector
 */

template <std::size_t T>
class Grid {

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! it could be overloaded

  Grid(
    const Point<T>& lowerBound,
    const Point<T>& upperBound,
    const std::array<std::size_t, T>& dimensions
  );

  //! Documentation TODO haven't used it yet
  const Point<T>& GetPoint(const std::array<std::size_t, T>& indices) const{};
  
  const std::vector<Point<T>>& GetPoints() const {
    return mPoints;
  };
  
  //! Documentation TODO
  const std::array<std::size_t, T> GetDim() const {return N};

  const std::array<double, T> GetPaces() const {return h};

  std::size_t GetIndex(const std::array<std::size_t, T>& indices) const{

    std::size_t idx = 0;

    for (std::size_t i = 0; i < T; ++i) {
        idx = idx * dim[i] + indices[i];
    }

    return idx;

  };  

  //! Documentation TODO

  std::array<std::size_t, T> GetIndices(std::size_t index) const{
    
    std::array<std::size_t, T> indices;

    for (std::size_t i = T; i-- > 0;) {
        indices[i] = idx % dim[i];
        idx /= dim[i];
    }

    return indices;
  };
  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

protected: 

  //! Number of points along each axis
  std::array<std::size_t, T> N;

  //! Paces along each axis
  std::array<double, T> h;

  //! All points stored in a contiguous vector
  std::vector<Point<T>> mPoints;

};

/* -------------------------------------------------------------------------- */
#endif // __GRID__HH__