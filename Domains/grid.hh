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
 * To access a particular index the function Get index maps it over the vector
 */

template <std::size_t T>
class Grid {

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  const Point<T>& GetPoint(const std::array<std::size_t, T>& indices) const{};
  
  //! Documentation TODO
  const std::array<std::size_t, T> GetDim() const;


  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

protected: 

  //! Documentation TODO
  std::size_t GetIndex(const std::array<std::size_t, T>& indices) const;

  std::array<std::size_t, T> GetIndices(std::size_t index) const;

  //! Number of points along each axis
  std::array<std::size_t, T> N;

  //! Paces along each axis
  std::array<double, T> h;

  //! All points stored in a contiguous vector
  std::vector<Point<T>> mPoints;

};

/* -------------------------------------------------------------------------- */
#endif // __GRID__HH__