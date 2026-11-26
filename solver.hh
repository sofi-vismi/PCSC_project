#ifndef __SOLVER__HH__
#define __SOLVER__HH__

/* -------------------------------------------------------------------------- */

/**
  * Documentation TODO
  */

class Solver{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  double Solve();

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
