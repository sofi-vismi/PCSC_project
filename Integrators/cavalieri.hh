#ifndef __CAVALIERI__HH__
#define __CAVALIERI__HH__

/* -------------------------------------------------------------------------- */
#include "solver.hh"

/**
  * Documentation TODO
  */
template <std::size_t T>
class Cavalieri: public Solver<T>{

  Cavalieri(const Function& fun, const Domain<T>& domain)
    : Solver<T>(fun, domain) {}

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

protected:

  //! Documentation TODO
  double SolveOverGrid(const Grid<T>& grid) const override{
  
  double sum = 0;
  std::size_t k = 0;
  std::array<std::size_t, T> dim = grid.GetDim();
  std::array<std::size_t, T> indices;

  for (const auto& p : grid.mPoints) {

    indices = grid.Getindices(k);
    double weigth = 1;
  
    for (std::size_t i = 0; i < T; ++i) {

        if (indices[i] != 0 && indices[i] != dim [i]-1){
          if (indices[i]%2 != 0){
            weigth *=4;
          } else {
              weigth *= 2;
            }
        }
    }

    sum += mFun.evaluate(p) * weigth;
  }

  std::array<std::size_t, T> h = grid.GetPaces();

  for (std::size_t i = 0; i < T; ++i) {
      sum *= grid.h[i]/3.;
  }

  return sum;
  }

};

/* -------------------------------------------------------------------------- */
#endif //__CAVALIERI__HH__
