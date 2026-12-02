#ifndef __MIDPOINT__HH__
#define __MIDPOINT__HH__

/* -------------------------------------------------------------------------- */
#include "solver.hh"

/**
  * Documentation TODO
  */
template <std::size_t T>
class Midpoint: public Solver<T>{

  Midpoint(const Function& fun, const Domain<T>& domain)
    : Solver<T>(fun, domain) {}

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */


protected:

  //! Documentation TODO
  void SetWeigth() override {
    
    for (int k=0; k< this->)
    std::array<std::size_t, T> indices = grid.Getindices(k);
    double weigth = 1;
  
    for (std::size_t i = 0; i < T; ++i) {

        if (indices[i] == 0)|| (indices[i] == dim [i]-1){
          weigth *= 0.5;
        }
    }

  }

  double SolveOverGrid(const Grid<T>& grid) const override{
  
  double sum = 0;
  std::array<std::size_t, T> h = grid.GetPaces();


  for (const auto& p : grid.mPoints) {

    Point<T> midpoint = p;

    for (std::size_t i = 0; i < T; ++i) {
        midpoint.coor[i] += grid.h[i] / 2.0;
    }

    sum += mFun.evaluate(midpoint);
  }

  for (std::size_t i = 0; i < T; ++i) {
      sum *= grid.h[i];
  }
  return sum;
  }

/* -------------------------------------------------------------------------- */
#endif //__MIDPOINT__HH__
