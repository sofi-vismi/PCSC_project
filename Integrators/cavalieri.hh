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
    Cavalieri() = default;
    
    // Assemble points
    std::vector<double> GetPoints() const override{

    }

    // Assemble weigths
    std::vector<double> GetPoints() const override{

    }

    // Deconstructor
    ~Cavalieri() override = default;



};

/* -------------------------------------------------------------------------- */
#endif //__CAVALIERI__HH__
