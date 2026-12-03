#ifndef __SOLVER__HH__
#define __SOLVER__HH__

/* -------------------------------------------------------------------------- */
#include <cmath>
#include "domain.hh"
#include "function.hh"
#include "quadAxis.hh"

/**
  * Documentation TODO
  * We are implementing a generale quatratura method
  * It is left to the derivated classes to chose weigth and evaluations points, 
  * thus varying the quadratura method
  */
 
template <std::size_t DIM>
class Solver {

public:

    // Constructors
    Solver() = default;

    Solver(const Function& fun,
           const Domain<DIM>& domain,
           const std::array<std::unique_ptr<QuadAxis>, DIM>& axes)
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

    // Set the Last level depth, default state at 10
    void SetRecursiveDepth(std::size_t d){
       LAST = d; return; 
    }
    
    // Deconstructor
    ~Solver() = default; 



private:

    // Is the recursive function that solves the problem
    double SolveRecursive(std::size_t level, Element<DIM> elem){
       
      int flag = mDomain.HowManyInside(elem);

      // I check wheter the element it's completly outside 
      if (flag == 0)){
        return 0;
      }

      // wether it's completly inside
      if (flag == std::pow(2, DIM)){
        return SolveOverElem(elem);
      }

      // wheter i'm at the last level
      if (level = LAST ){
        if (flag >= std::pow(2, DIM)/2)
          return SolveOverElem(elem);
        return 0;
      }
      
      // otherwise we subdivide the element
      std::vector<Element<DIM>> elem_subset = elem.SubdivideElement();

      double sum = 0;
      for (auto& elem_new in elem_subset){
        sum += SolveRecursive(++level, elem_new);
      }

      return sum;
    }

    // Once we know one element is inside we solve over the element
    double SolveOverElement(Element<DIM>& elem) const{

      std::vector<Point<DIM>> evalPoints = Unit2My(elem);

      double sum = 0;

      for (auto& ePoint in evalPoints){
        sum += mFun.Evaluate(ePoint.GetCoor()) * ePoint.GetWeigth();
      }

      return sum;
    }

    // To get from the axes the quad over the unit element
    std::vector<Point<DIM>> QuadOverUnit(){

      std::array<std::size_t, DIM> sizes;
      std::array<std::size_t, DIM> divisors;

      std::size_t totalPoints = 1;

      // Get the number of points along each axis
      for (std::size_t i = 0; i < DIM; ++i) {
          sizes[i] = mAxes[i].get().GetPoints().size();
          totalPoints *= sizes[i];
      }

      // Compute the divisors
      for (std::size_t i = 0; i < DIM; ++i) {
          divisors[i] = 1;
          for (std::size_t j = i + 1; j < DIM; ++j) {
              divisors[i] *= sizes[j];
          }
      }

      // Initialize points
      std::vector<Point<DIM>> p(totalPoints);

      // Build the Cartesian product
      for (std::size_t k = 0; k < totalPoints; ++k) {

        double w = 1;

        for (std::size_t i = 0; i < DIM; ++i) {

            const auto& points = mAxes[i].get().GetPoints();
            const auto& weights = mAxes[i].get().GetWeights();

            std::size_t idx = (k / divisors[i]) % sizes[i];

            p[k][i] = points[idx];
            w *= weights[idx];
        }
        p[k].SetWeigth(w);
      }

      return p;
    };

    // To map from any refernce unit element to my element 
    // IM ASSUMING THE ELEMTNS ARE PARALLELEPIPEDI, REGULAR ONES
    std::vector<Poin<DIM>> Unit2My(Element<DIM> elem){

      Point<DIM> b = elem.GetMax();
      Point<DIM> a = elem.GetMin();
      std::vector<Poin<DIM>> res(mUnit.size()); 

      auto it_res = res.begin();
      auto it_unit = mUnit.begin();


      while (it_res != res.end() && it_unit != mUnit.end()) {
          *it_res = ((*it_unit) * (b - a) + (b + a))/2;
          
          double scaling = 1;
          
          for( int i = 0; i<DIM; i++){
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
    std::array<std::reference_wrapper<const QuadAxis>, DIM>;

    // I only calculate the unit quad once, then only convert
    std::vector<Point<DIM>> mUnit;

    // Last level i'm willing to reach
    std::size_t LAST = 10;

};

/* -------------------------------------------------------------------------- */
#endif //__SOLVER__HH__
