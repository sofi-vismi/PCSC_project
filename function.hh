#ifndef __FUNCTION__HH__
#define __FUNCTION__HH__

/* -------------------------------------------------------------------------- */

/**
  * Documentation TODO
  */

template <std::size_t T>
class Function{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  virtual double Evaluate(const std::array<double, T>& x) const = 0;

};

/* -------------------------------------------------------------------------- */
#endif //__FUNCTION__HH__
