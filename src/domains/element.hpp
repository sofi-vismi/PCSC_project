#ifndef __ELEMENT__HH__
#define __ELEMENT__HH__

#include <vector>
#include <array>
#include <cstddef>
#include <limits>
#include "point.hpp"



/* -------------------------------------------------------------------------- */

/**
  * Is the base element on which we actually integrate. 
  * We do NOT implement composite quad method over the single element
  * We DIVIDE INTO SUB ELEMENTs (which are themself elements), and then again, only simple quad.
 */

template <std::size_t DIM>
class Element {

public:
    
  static constexpr double MIN = std::numeric_limits<double>::lowest();
  static constexpr double MAX = std::numeric_limits<double>::max();
  
  // Constructor
  Element() = default; // add whatever other constructor we need

  // to Access points
  std::vector<Point<DIM>> GetPoints() const { 
    return mPoints;
  }; 

  // to subdivide the element into 2^DIM sub elements
  std::vector<Element<DIM>> SubdivideElement() const{

  }

  
   // get min for each coordinate
  Point<DIM> GetMin() const{
    Point<DIM> min;
    for (int i = 0; i < DIM; i++){
      min[i] = MIN;
      for (auto& p in mPoints){
        if (p[i] < min[i]){
          min[i] = p[i];
        }
      }
    }
    return min;
  } 

  // get max for each coordinate
  Point<DIM> GetMax() const{
    Point<DIM> max;
    for (int i = 0; i < DIM; i++){
      max[i] = MAX;
      for (auto& p in mPoints){
        if (p[i] > max[i]){
          max[i] = p[i];
        }
      }
    }
    return max;
  }  
   



  // Deconstructor
  ~Element() = default;

private: 

  // Returns numeber of points ( it's used to chack implementation)
  /* okay not ot implemented but to be done*/

  // the point that define the element (2^DIM)
  std::vector<Point<DIM>> mPoints;

};

/* -------------------------------------------------------------------------- */
#endif // __ELEMENT__HH__