#ifndef __ELEMENT__HH__
#define __ELEMENT__HH__

#include <vector>
#include <array>
#include <cstddef>
#include "Point.hh"

/* -------------------------------------------------------------------------- */

/**
 * Documentation TODO
 * the takes for each coordinate its minimal and maximal value and the 
 * number of points for each axis 
 * 
 * The grid itself is a vector of points
 * 
 * To access a particular index the function GetIndex maps it over the vector
 */

template <std::size_t T>
class Element {

public:

  // Constructor
  Element() = default; // add whatever other constructor we need

  // to Access points
  std::vector<Point<T>> GetPoints() const { 
    return mPoints;
  }; 

  // to subdivide the element into 2^T sub elements
  std::vector<Element<T>> SubdivideElement() const{

  }

  // To map from any refernce unit element to my element
   std::vector<Poin<T>> Unit2My(std::vector<Point<T>> unit){

  }

  // Deconstructor
  ~Element() = default;

protected: 

  // Returns numeber of points ( it's used to chack implementation)
/* okay not ot implemented but to be done*/

  // the point that define the element (2^T)
  std::vector<Point<T>> mPoints

};

/* -------------------------------------------------------------------------- */
#endif // __GRID__HH__