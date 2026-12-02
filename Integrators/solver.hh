#ifndef __SOLVER__HH__
#define __SOLVER__HH__

/* -------------------------------------------------------------------------- */

/**
  * Documentation TODO
  * We are implementing a generale quatratura method
  * It is left to the derivated classes to chose weigth and evaluations points, 
  * thus varying the quadratura method
  */
 
template <std::size_t T>
class Solver {

public:

    // Constructors
    Solver() = default;

    Solver(const Function& fun,
           const Domain<T>& domain,
           const std::array<std::unique_ptr<QuadAxis>, T>& axes)
        : mFun(fun),
          mDomain(domain),
          mAxes(axes) {}


    // Is called to solve the problem, set parameters and calls teh recursive
    double Solve() const{

    }

    // Deconstructor


private:

    // Is the recursive function that solves the problem
    double SolveRecursive(std::size_t level){

    }

    // Once we know one element is inside we solve over the element
    double SolveOverElement(Element<T>& elem) const{

    }

    // To get from the axes the quad over the unit element
    std::vector<Points> QuadOverUnit(){

    }

    // To map from unit element to my element
    std::vector<Point> Unit2My(){

    }

    // the function to be evaluated
    Function& mFun;

    // The general Domain
    Domain& mDomain;

    // the collection of axes over which we quadratura
    std::array<std::unique_ptr<QuadAxis>, T> mAxes;

    // I only calculate the unit quad once, then only convert
    std::vector<Point> mUnit;
};

/* -------------------------------------------------------------------------- */
#endif //__SOLVER__HH__
