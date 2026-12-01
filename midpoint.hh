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
  double SolveOverGrid(Grid& mGrid) override{
  
  for (auto& p : mPoints) {

    double weight = 1.0;

    for (std::size_t i = 0; i < T; ++i) {
        weight *= h(i, p[i]);
    }

    sum += weight * f(p);
  }
  }

/* -------------------------------------------------------------------------- */
#endif //__MIDPOINT__HH__
