#ifndef __MIDPOINT__HH__
#define __MIDPOINT__HH__

/* -------------------------------------------------------------------------- */
#include "solver.hh"

/**
  * Documentation TODO
  */
template <std::size_t T>
class Midpoint: public Solver<T>{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */


protected:

  //! Documentation TODO
  double SolveOverGrid(Grid& mGrid) override;

/* -------------------------------------------------------------------------- */
#endif //__MIDPOINT__HH__
