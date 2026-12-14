#ifndef MATRIX_UTILS_HPP
#define MATRIX_UTILS_HPP

#include <cstddef>
#include <iosfwd>

namespace sumtsov
{
  std::istream &readMatrixHeader(std::istream &in, size_t &rows, size_t &cols);
  std::istream &readMatrixData(std::istream &in, size_t rows, size_t cols, int *data);
  void writeMatrix(std::ostream &out, const int *data, size_t rows, size_t cols);
}

#endif
