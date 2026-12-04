#ifndef __GEOMETRY__HH__
#define __GEOMETRY__HH__

#include <vector>
#include "element.hpp"

/* -------------------------------------------------------------------------- */

/**
  * Geometry -> given our starting domain it recursive define
  * the elements, thus the geoemtry, over which we work
  */

template <std::size_t DIM>
class Geometry{

  public:

    // Return the obatined geometry
    std::vector<Element<DIM>>& getGeometry() const {
      return mGeom;
    } 
    
    // Set the Last level depth, default state at 10
    void SetRecursiveDepth(std::size_t d){
       LAST = d; return; 
    }

    // Is the recursive function that solves the problem
    double SolveRecursive(std::size_t level, Element<DIM> elem){
       
      int flag = mDomain.HowManyInside(elem);

      // I check wheter the element it's completly outside 
      if (flag == 0)){
        return 0;
      }

      // wether it's completly inside
      if (flag == std::pow(2, DIM)){
        return SolveOverElem(elem);
      }

      // wheter i'm at the last level
      if (level = LAST ){
        if (flag >= std::pow(2, DIM)/2)
          return SolveOverElem(elem);
        return 0;
      }
      
      // otherwise we subdivide the element
      std::vector<Element<DIM>> elem_subset = elem.SubdivideElement();

      double sum = 0;
      for (auto& elem_new in elem_subset){
        sum += SolveRecursive(++level, elem_new);
      }

      return sum;
    }
    
    
    // Last level i'm willing to reach
    std::size_t LAST = 10;

    // the geometry descrbied as a collection of elements
    std::vector<Element<DIM>> mGeom;
  };

  #endif // __GEOMETRY__HH__