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
          mProblem(domain, axes) {}

    // 
    double Solve() const{

      double sum = 0;
      EvalPoint<DIM> p;

      for (auto& ePoint in mProblem.GetEvalPoints()){
        p = domain.map(ePoint);
        sum += mFun.evaluate(p.getPoint()) * p.getWeigth();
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

    // The problem im solving, with its own geometry and Quad method
    Problem<DIM> mProblem;



};

/* -------------------------------------------------------------------------- */
#endif //__SOLVER__HH__
