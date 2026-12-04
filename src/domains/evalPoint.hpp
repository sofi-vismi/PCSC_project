ifndef __EVALPOINT__HH__
#define __EVALPOINT__HH__

#include <array>
#include <cstddef>
#include <stdexcept>
/**
 * a Sigle point with an associated weigth
 * DIM is dimension
 */

template <std::size_t DIM>
class EvalPoint : public Point<DIM> {
public:

    EvalPoint() = default;

    EvalPoint(const std::array<double, DIM>& coordinates, double weight)
        : Point<DIM>(coordinates), mWeight(weight) {}

    ~EvalPoint() = default;

    double GetWeight() const {
        return mWeight;
    }

    void SetWeight(double w) {
        mWeight = w;
    }

private:
    double mWeight = 1.0;
};

#endif // __EVALPOINT__HH__