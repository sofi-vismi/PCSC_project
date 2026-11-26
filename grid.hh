#ifndef __GRID__HH__
#define __GRID__HH__

/* -------------------------------------------------------------------------- */

/**
  * Documentation TODO
  * cointains the dsitrubuition of the points over the axis that define the grid
  * the internal point are the orthogonal projection of the ones on the axis
  */

class Grid{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  const std::vector<double>& GetAxis(int i);


  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

protected:

  //!Documentation TODO
  std::array<std::vector<double>, T> mGrid;

};

/* -------------------------------------------------------------------------- */
#endif //__GRID__HH__
