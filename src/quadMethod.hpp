#ifndef __QUADMETHOD__HH__
#define __QUADMETHOD__HH__

#include <vector>
#include "element.hpp"

/* -------------------------------------------------------------------------- */

/**
  * QuadMethod -> given the quad method over the axes assembles the 
  * unit per our Quadrature method
  */

template <std::size_t DIM>
class QuadMethod{

  public:


private: 
  // To get from the axes the quad over the unit element
  std::vector<EvalPoint<DIM>> AssembleUnit(){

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

  // Get unit
  std::vector<EvalPoint<DIM>>& getUnit() const {
    return mUnit;
  }
    
   

    // the collection of axes over which we quadratura
    std::array<std::reference_wrapper<const QuadAxis>, DIM> mAxes;

    // I only calculate the unit quad once, then only convert
    std::vector<EvalPoint<DIM>> mUnit;
  };

  #endif //__QUADMETHOD__HH__
