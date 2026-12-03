#ifndef __CAVALIERI__HH__
#define __CAVALIERI__HH__

/* -------------------------------------------------------------------------- */
#include "QuadAxis.hh"

/**
  * Documentation TODO
  */

class Cavalieri: public QuadAxis{

  public : 

    // Constructor
    Cavalieri()  {
        AssemblePoints();
        AssembleWeights();
    }    
    
    // Deconstructor
    ~Cavalieri() override = default;


protected:

    // We assemble points
    void AssemblePoints() override {
        
    }

    // We assemble Weigths
    void AssembleWeights() override {
        
    }

};

/* -------------------------------------------------------------------------- */
#endif //__CAVALIERI__HH__
