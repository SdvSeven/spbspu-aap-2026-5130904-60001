#ifndef MATRIX_VARIANTS_HPP
#define MATRIX_VARIANTS_HPP

#include <cstddef>

namespace sumtsov
{
  size_t countSaddlePoints(const int *data, size_t rows, size_t cols);
  size_t minOf(size_t a, size_t b);
  void buildTopLeftSquare(const int *data, size_t cols, size_t n, int *square);
  void transformSpiralTopLeftClockwise(int *square, size_t n);
}

#endif
