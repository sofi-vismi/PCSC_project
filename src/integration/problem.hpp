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
      Problem (const Domain<DIM>& domain,
           const std::array<std::reference_wrapper<const QuadAxis>, DIM>& axes)
        : mGeom(domain),
          mQuadM(axes) {}

  
  // For each eleemnt of my geometry i obtain its evaluation points
  // and put all of it in a vector
  std::vector<EvalPoint<DIM>> GetEvalPoints() const{
    return mEvalPoints;
  }

  



  private: 

    void AssembelEvalPoints(){
      for (auto& elem in mGeom.getGeometry()){
        mEvalPoints.insert(mEvalPoint.end(), (unit2My(elem)).begin(), (unit2My(elem)).end());
      }

    }

  // To map from any refernce unit element to my element 
  // IM ASSUMING THE ELEMTNS ARE PARALLELEPIPEDI, REGULAR ONES
    std::vector<EvalPoint<DIM>> Unit2My(Element<DIM>& elem){

      Point<DIM> b = elem.GetMax();
      Point<DIM> a = elem.GetMin();
      std::vector<Point<DIM>>& mUnit = mQuadM.getUnit();

      std::vector<EvalPoint<DIM>> res(mUnit.size()); 

      auto it_res = res.begin();
      auto it_mUnit = mUnit.begin();


      while (it_res != res.end() && it_mUnit != mUnit.end()) {
          *it_res = ((*it_mUnit) * (b - a) + (b + a))/2;
          
          double scaling = 1;
          
          for( int i = 0; i<DIM; i++){
            scaling *= ((b-a)/2)[i];
          }
          (*it_res).SetWeigth(scaling * (*it_mUnit).GetWeigth());

          ++it_res;
          ++it_mUnit;
      }
      return res;
    }

    QuadMethod<DIM> mQuadM;
    
    Geometry<DIM> mGeom;
    
    std::vector<EvalPoint<DIM>> mEvalPoints{};
 
  };

#endif // __PROBLEM__HH__