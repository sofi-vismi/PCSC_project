#ifndef __FUNCTION__HH__
#define __FUNCTION__HH__

#include <array>

/* -------------------------------------------------------------------------- */

/**
  * 
  * Gets a point ( or a vector of points?) and then evaluates the function at the point
  * 
  * Could be turned into an abstract class as different implementation of 
  * the evauation could be implemented
  */

template <std::size_t DIM>
class Function{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  virtual double Evaluate(const std::array<double, DIM>& x) const = 0;

};

/* -------------------------------------------------------------------------- */
#endif //__FUNCTION__HH__
