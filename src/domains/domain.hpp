#ifndef __DOMAIN__HH__
#define __DOMAIN__HH__

#include <vector>
#include "element.hpp"

/* -------------------------------------------------------------------------- */

/**
  * Domain is supposed two have to things:
  * a function that given a point tells u wheter u're inside or outside
  * a starting grid of points, that also set the refinmets (I guess?)
  * 
  * Could be turned into a abstract class, as different implementation of 
  * the evauation could be implemented
  */

template <std::size_t DIM>
class Domain{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  // Constructor
  Domain() = default;

  // Numero di Elementi
  std::size_t GetNumOfElement() const {
      return mDomain.size();
  };

  // Given an element it ask how many vertices inside
  int HowManyInside(Element<DIM> elem) const{

  }

  // Deconstructor
  ~Domain() = default
  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

protected:

  // collection of elements
  std::vector<Element<DIM>> mDomain;

};

/* -------------------------------------------------------------------------- */
#endif //__DOMAIN__HH__
