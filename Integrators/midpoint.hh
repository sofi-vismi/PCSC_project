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
    Midpoint() = default; 
    
    // Assemble points
    std::vector<double> GetPoints() const override{

    }

    // Assemble weigths
    std::vector<double> GetPoints() const override{

    }

    // Deconstructor
    ~Midpoint() override = default;

  }

/* -------------------------------------------------------------------------- */
#endif //__MIDPOINT__HH__
