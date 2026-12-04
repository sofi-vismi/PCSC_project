#ifndef __CAVALIERI__HH__
#define __CAVALIERI__HH__

/* -------------------------------------------------------------------------- */
#include <vector>
#include "quadAxis.hpp"


/**
  * Assembles CAvalieri points and Weigths
  */

class Cavalieri: public QuadAxis{

  public : 

    // Constructor
    Cavalieri()  {
        AssemblePoints();
        AssembleWeigths();
    }    
    
    // Deconstructor
    ~Cavalieri() override = default;


protected:

    // We assemble points
    std::vector<double> AssemblePoints() override {
      std::vector<double> points;

      points[0] = -1;
      points[1] = 0;  
      points[2] = 1;   

      return points;    
    }

    // We assemble Weigths
    std::vector<double> AssembleWeigths() override {
      std::vector<double> weigth;

      weigth[0] = 1.0/3;     
      weigth[1] = 4.0/3; 
      weigth[2] = 1.0/3;

      return weigth; 
        
    }
};

/* -------------------------------------------------------------------------- */
#endif //__CAVALIERI__HH__
