#ifndef __MIDPOINT__HH__
#define __MIDPOINT__HH__

/* -------------------------------------------------------------------------- */
#include <vector>
#include "quadAxis.hpp"
/**
  * Assembles Midpoints Points and Weigths
  */


class Midpoint: public QuadAxis{
  public : 

    // Constructor
     Midpoint() {
        mPoints = AssemblePoints();
        mWeigths = AssembleWeigths();
    }    
    
    // Deconstructor
    ~Midpoint() override = default;


protected:

    // We assemble points
    std::vector<double> AssemblePoints() override {
      std::vector<double> points;

      points[0] = 0;

      return points;    
    }

    // We assemble Weigths
    std::vector<double> AssembleWeigths() override {
      std::vector<double> weigth;

      weigth[0] = 2;     

      return weigth; 
        
    }
  };

/* -------------------------------------------------------------------------- */
#endif //__MIDPOINT__HH__
