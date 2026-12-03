#ifndef __MIDPOINT__HH__
#define __MIDPOINT__HH__

/* -------------------------------------------------------------------------- */
#include "QuadAxis.hh"

/**
  * Documentation TODO
  */


class Midpoint: public QuadAxis{
  public : 

    // Constructor
     Midpoint() {
        AssemblePoints();
        AssembleWeights();
    }    
    
    // Deconstructor
    ~Midpoint() override = default;


protected:

    // We assemble points
    void AssemblePoints() override {
        
    }

    // We assemble Weigths
    void AssembleWeights() override {
        
    }


  };

/* -------------------------------------------------------------------------- */
#endif //__MIDPOINT__HH__
