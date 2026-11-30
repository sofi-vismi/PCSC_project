#ifndef __GRID__HH__
#define __GRID__HH__

#include <vector>
#include <array>

/* -------------------------------------------------------------------------- */

/**
 * Documentation TODO
 * Contains the distribution of the points over the axes that define the grid.
 * The internal points are the orthogonal projections of the ones on the axes.
 */

template <std::size_t T>
class Grid {

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  const Point GetAxis(int i) const;
  const std::array<int,3> GetDim() const;




  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

protected:

  //! Documentation TODO
  std::array<std::vector<double>, T> mGrid;
  std::array<int,3> dim;

};

/* -------------------------------------------------------------------------- */
#endif // __GRID__HH__