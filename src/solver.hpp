#ifndef __SOLVER__HH__
#define __SOLVER__HH__

/* -------------------------------------------------------------------------- */
#include <cmath>
#include "domain.hh"
#include "function.hh"
#include "quadAxis.hh"

/**
  * We are implementing a generale quatratura method
  * the method varies by changing the quadratur method over the axes
  */
 
template <std::size_t DIM>
class Solver {

public:

    // Constructors
    Solver() = default;

    Solver(const Function& fun,
           const Domain<DIM>& domain,
           const std::array<std::reference_wrapper<const QuadAxis>, DIM>& axes)
        : mFun(fun),
          mDomain(domain),
          mAxes(axes) {}

    // Is called to solve the problem, set parameters and calls the recursive. 
    // It calls for also QuadOverUnit which which calculates once and for all the 
    // Quad points and weigth for the specific solver
    double Solve() const{
      std::size_t level = 0;
      double sum = 0;
      mUnit = QuadOverUnit();

      for (auto& elem in mDomain.GetElements()){
        sum += SolveRecursive(level, elem);
      }
      return sum;
    }


    // Deconstructor
    ~Solver() = default; 



private:
  // the function to be evaluated
    Function& mFun;

    // The general Domain
    Domain& mDomain;



};

/* -------------------------------------------------------------------------- */
#endif //__SOLVER__HH__
