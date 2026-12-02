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
      {
        Function mFun(fun);
        Domain<T> mDomain(domain);
        std::vector<double> mWeigth = NULL;
       }

  //! we solve over the whole domain by iterating over the grids
  double Solve() {
    double sum = 0; 

    for (const auto& grid : mDomain.mDomain) {
      mWeigth = this->SetWeigth(grid)
      sum += SolveOverGrid(grid);
    }
    return sum;
  } const;

protected:

  //! We solve over each grid
  virtual double SolveOverGrid(const Grid<T>& grid) const = 0;

  virtual void SetWeigth(Grid<T>&) = 0;
  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

protected:

  //!Documentation TODO
  Function mFun;
  //!Documentation TODO
  Domain<T> mDomain;

  std::vector<double> mWeights;
  

};

/* -------------------------------------------------------------------------- */
#endif //__SOLVER__HH__
