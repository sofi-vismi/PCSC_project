#ifndef __GRID__HH__
#define __GRID__HH__

#include <vector>
#include <array>
#include <cstddef>
#include "Point.hh"

/* -------------------------------------------------------------------------- */

/**
 * Documentation TODO
 * Contains the distribution of points over the axes that define the grid.
 * Internal points are obtained from the Cartesian product of the axes.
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

  std::array<std::size_t, T> TGetIndices(std::size_t index) const;

  //! Number of points along each axis
  std::array<std::size_t, T> N;

  //! Paces along each axis
  std::array<double, T> h;

  //! All points stored in a contiguous vector
  std::vector<Point<T>> mPoints;

};

/* -------------------------------------------------------------------------- */
#endif // __GRID__HH__