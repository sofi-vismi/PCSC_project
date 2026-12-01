#ifndef __CAVALIERI__HH__
#define __CAVALIERI__HH__

/* -------------------------------------------------------------------------- */
#include "solver.hh"

/**
  * Documentation TODO
  */
template <std::size_t T>
class Cavalieri: public Solver<T>{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

protected:

  //! Documentation TODO
  double SolveOverGrid();

};

/* -------------------------------------------------------------------------- */
#endif //__CAVALIERI__HH__
