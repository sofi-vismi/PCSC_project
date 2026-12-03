#ifndef __SOLVER__HH__
#define __SOLVER__HH__

/* -------------------------------------------------------------------------- */
#include "Domain.hh"
#include "Function.hh"
#include "Trapezoid.hh"
#include "Cavalieri.hh"
#include "Midpoint.hh"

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
      std::size_t level = 0;
      double sum = 0;
      mUnit = QuadOverUnit();

      for (auto& elem in mDomain.GetElements()){
        sum += SolveRecursive(level, elem);
      }
      return sum;
    }

    // Set the Last level depth, default ste at 10
    void SetRecursiveDepth(std::size_t d){
       LAST = d; return; }
    
       // Deconstructor
    ~Solver() = default; 



private:

    // Is the recursive function that solves the problem
    double SolveRecursive(std::size_t level, Element<T> elem){
      
      // I check wheter the element it's completly inside or wheter 
      // we have reached the last level
      if (mDomain.IsItInside(elem) == True || level = LAST){
        return SolveOverElem(elem);
      }
      
      // otherwise we subdivide the element
      std::vector<Element<T>> elem_subset = elem.SubdivideElement();

      double sum = 0;
      for (auto& elem_new in elem_subset){
        sum += SolveRecursive(level++, elem_new);

      }

      return sum;
    }

    // Once we know one element is inside we solve over the element
    double SolveOverElement(Element<T>& elem) const{

      std::vector<Point<T>> evalPoints = Unit2My(elem);

      double sum = 0;

      for (auto& ePoint in evalPoints){
        sum += mFun.Evaluate(ePoint) * ePoint.GetWeigth();
      }

      return sum;
    }

    // To get from the axes the quad over the unit element
    std::vector<Point<T>> QuadOverUnit(){

      std::array<std::size_t, T> sizes;
      std::array<std::size_t, T> divisors;

      std::size_t totalPoints = 1;

      // Get the number of points along each axis
      for (std::size_t i = 0; i < T; ++i) {
          sizes[i] = mAxes[i].get().GetPoints().size();
          totalPoints *= sizes[i];
      }

      // Compute the divisors
      for (std::size_t i = 0; i < T; ++i) {
          divisors[i] = 1;
          for (std::size_t j = i + 1; j < T; ++j) {
              divisors[i] *= sizes[j];
          }
      }

      // Initialize points
      std::vector<Point<T>> p(totalPoints);

      // Build the Cartesian product
      for (std::size_t k = 0; k < totalPoints; ++k) {

          for (std::size_t i = 0; i < T; ++i) {

              const auto& points = mAxes[i].get().GetPoints();
              const auto& weights = mAxes[i].get().GetWeights();

              std::size_t idx = (k / divisors[i]) % sizes[i];

              p[k][i] = points[idx];
              p[k].mWeight *= weights[idx];
          }
      }

      return p;
    };

    // To map from any refernce unit element to my element 
    // IM ASSUMING THE ELEMTNS ARE PARALLELEPIPEDI, REGULAR ONES
    std::vector<Poin<T>> Unit2My(Element<T> elem){

      Point<T> b = elem.GetMax();
      Point<T> a = elem.GetMin();
      std::vector<Poin<T>> res(mUnit.size()); 

      auto it_res = res.begin();
      auto it_unit = mUnit.begin();



      while (it_res != res.end() && it_unit != mUnit.end()) {
          *it_res = ((*it_unit) * (b - a) + (b + a))/2;
          
          double scaling = 1;
          
          for( int i = 0; i<T; i++){
            scaling *= ((b-a)/2)[i];
          }
          (*it_res).SetWeigth(scaling * (*it_unit).GetWeigth());

          ++it_res;
          ++it_unit;
      }
      return res;
    }
    // the function to be evaluated
    Function& mFun;

    // The general Domain
    Domain& mDomain;

    // the collection of axes over which we quadratura
    std::array<std::reference_wrapper<const QuadAxis>, T>;

    // I only calculate the unit quad once, then only convert
    std::vector<Point<T>> mUnit;

    // Last level i'm willing to reach
    std::size_t LAST = 10;

};

/* -------------------------------------------------------------------------- */
#endif //__SOLVER__HH__
