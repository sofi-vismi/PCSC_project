#ifndef __DOMAIN__HH__
#define __DOMAIN__HH__

#include <vector>
#include "Element.hh"

/* -------------------------------------------------------------------------- */

/**
  * Domain is supposed to be given a whatever thing and then divide them 
  * into "rectangles", and then for each rectangle to create a Grid. It is the one 
  * who calls the grid constructor.
  * 
  * The grid constructor takes for each axis its minimal and maximal value and the 
  * number of points for each axis 
  */

template <std::size_t DIM>
class Domain{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
// we're missing constructor and destructors

  // Constructor
  Domain();

  // Numero di Elementi
  std::size_t GetNumOfElement() const {
      return mDomain.size();
  };

  // Given an element it ask wheter it's completlely inside
  // True if so, False otherwise
  bool IsItInside(Element<DIM> elem) const{

  }
  
  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

protected:

  // collection of elements
  std::vector<Element<DIM>> mDomain;

};

/* -------------------------------------------------------------------------- */
#endif //__DOMAIN__HH__
