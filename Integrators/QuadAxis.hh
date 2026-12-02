#ifndef __QUAD__HH__
#define __QUAD__HH__

/* -------------------------------------------------------------------------- */

/**
  * Documentation TODO
  * We are implementing a generale quatratura method
  * It is left to the derivated classes to chose weigth and evaluations points, 
  * thus varying the quadratura method over the axis
  */
 
class QuadAxis {
  public : 

    // Constructor Virtual
    QuadAxis() = default;
    
    // Assemble points
    virtual std::vector<double> GetPoints() const = 0;
    
    // Assemble weigths
    virtual std::vector<double> GetWeigth() const = 0;

    // Deconstructor
    virtual ~QuadAxis() = 0;


};

/* -------------------------------------------------------------------------- */
#endif //__QUAD__HH__
