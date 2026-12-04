#ifndef __TRAPEZOID__HH__
#define __TRAPEZOID__HH__

/* -------------------------------------------------------------------------- */
#include <vector>
#include "quadAxis.hpp"
/**
  * Assembles Trapezoid  Points and Weigths
  */

class Trapezoid: public QuadAxis{
  public : 

    // Constructor
    Trapezoid() {
        mPoints = AssemblePoints();
        mWeigths = AssembleWeigths();
    }

    //Deconstructor
    ~Trapezoid() override = default;



protected:

    // We assemble points
    std::vector<double> AssemblePoints() override {
      std::vector<double> points;

      points[0] = -1;
      points[1] = 1;     

      return points;    
    }

    // We assemble Weigths
    std::vector<double> AssembleWeigths()  override {
      std::vector<double> weigth;

      weigth[0] = 1;     
      weigth[1] = 1;  

      return weigth; 
        
    }

};

/* -------------------------------------------------------------------------- */
#endif //__TRAPEZOID__HH__
