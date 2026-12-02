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
    Trapezoid() = default;
    
    // Assemble points
    std::vector<double> GetPoints() const override{

    }

    // Assemble weigths
    std::vector<double> GetPoints() const override{

    }

    //Deconstructor
    ~Trapezoid() override = default;

};

/* -------------------------------------------------------------------------- */
#endif //__TRAPEZOID__HH__
