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

    // Constructor 
    QuadAxis() = default;
  
    // Access points
    std::vector<double>& GetPoints() const {return mPoints;};
    
    // Access weigths
    std::vector<double>& GetWeigth() const {return mWeigths;};

    // Deconstructor
    virtual ~QuadAxis() = 0;

  protected:  

    // Assemble points
    virtual void AssemblePoints() const = 0;
    
    // Assemble weigths
    virtual void AssembleWeigths() const = 0;


    std::vector<double> mPoints;

    std::vector<double> mWeigths;

};

/* -------------------------------------------------------------------------- */
#endif //__QUAD__HH__
