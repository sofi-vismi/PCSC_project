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

  //! Documentation TODO
  double Solve() {
    double sum = 0; 

    for (const auto& grid : mDomain.mDomain) {
      sum += SolveOverGrid(grid);
    }
  }

protected:

  //! Documentation TODO
  virtual double SolveOverGrid()=0;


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
