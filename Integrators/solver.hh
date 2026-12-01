#ifndef __SOLVER__HH__
#define __SOLVER__HH__

/* -------------------------------------------------------------------------- */

/**
  * Documentation TODO
  */
template <std::size_t T>
class Solver{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! constructor tkaes a domain and a function
  Solver(const Function& fun, const Domain& domain)
      : mFun(fun), mDomain(domain) {}

  //! we solve over the whole domain by iterating over the grids
  double Solve() {
    double sum = 0; 

    for (const auto& grid : mDomain.mDomain) {
      sum += SolveOverGrid(grid);
    }
    return sum;
  }

protected:

  //! We solve over each grid
  virtual double SolveOverGrid(const Grid<T>& grid) = 0;
  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

protected:

  //!Documentation TODO
  Function mFun;
  //!Documentation TODO
  Domain mDomain;
  

};

/* -------------------------------------------------------------------------- */
#endif //__SOLVER__HH__
