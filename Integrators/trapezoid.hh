#ifndef __TRAPEZOID__HH__
#define __TRAPEZOID__HH__

/* -------------------------------------------------------------------------- */
#include "QuadAxis.hh"

/**
  * Documentation TODO
  */

class Trapezoid: public QuadAxis{
  public : 

    // Constructor
    Trapezoid() {
        AssemblePoints();
        AssembleWeights();
    }

    //Deconstructor
    ~Trapezoid() override = default;



protected:

    // We assemble points
    void AssemblePoints() override {
        
    }

    // We assemble Weigths
    void AssembleWeights() override {
        
    }

};

/* -------------------------------------------------------------------------- */
#endif //__TRAPEZOID__HH__
