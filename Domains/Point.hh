#ifndef __POINT__HH__
#define __POINT__HH__

#include <array>
#include <cstddef>

template <std::size_t T>
using Point = std::array<double, T>;

#endif // __POINT__HH__