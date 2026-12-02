#ifndef __TRAPEZOID__HH__
#define __TRAPEZOID__HH__

/* -------------------------------------------------------------------------- */
#include "solver.hh"

/**
  * Documentation TODO
  */

template <std::size_t T>
class Trapezoid: public Solver{

  Trapezoid(const Function& fun, const Domain<T>& domain)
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

    Point<T> midpoint = p;
    indices = grid.Getindices(k);
    double weigth = 1;
  
    for (std::size_t i = 0; i < T; ++i) {

        if (indices[i] == 0)|| (indices[i] == dim [i]-1){
          weigth *= 0.5;
        }
    }

    sum += mFun.evaluate(p) * weigth;
  }

  std::array<std::size_t, T> h = grid.GetPaces();
  
  for (std::size_t i = 0; i < T; ++i) {
      sum *= grid.h[i];
  }
  return sum;
  }


};

/* -------------------------------------------------------------------------- */
#endif //__TRAPEZOID__HH__
