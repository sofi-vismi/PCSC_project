#ifndef __PROBLEM__HH__
#define __PROBLEM__HH__

#include <vector>
#include "element.hpp"

/* -------------------------------------------------------------------------- */

/**
  * Problem -> given a geometry and a Quad method assembles the evaluation points
  */

template <std::size_t DIM>
class Problem{

  public:
  
    // To map from any refernce unit element to my element 
    // IM ASSUMING THE ELEMTNS ARE PARALLELEPIPEDI, REGULAR ONES
    std::vector<Poin<DIM>> Unit2My(Element<DIM> elem){

      Point<DIM> b = elem.GetMax();
      Point<DIM> a = elem.GetMin();
      std::vector<Poin<DIM>> res(mUnit.size()); 

      auto it_res = res.begin();
      auto it_unit = mUnit.begin();


      while (it_res != res.end() && it_unit != mUnit.end()) {
          *it_res = ((*it_unit) * (b - a) + (b + a))/2;
          
          double scaling = 1;
          
          for( int i = 0; i<DIM; i++){
            scaling *= ((b-a)/2)[i];
          }
          (*it_res).SetWeigth(scaling * (*it_unit).GetWeigth());

          ++it_res;
          ++it_unit;
      }
      return res;
    }
};

#endif // __PROBLEM__HH__