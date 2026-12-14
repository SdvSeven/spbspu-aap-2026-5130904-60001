#include "matrix-utils.hpp"

#include <istream>
#include <ostream>

namespace sumtsov
{
  std::istream &readMatrixHeader(std::istream &in, size_t &rows, size_t &cols)
  {
    long long rows_value = 0;
    long long cols_value = 0;

    in >> rows_value;
    if (!in || (rows_value < 0))
    {
      in.setstate(std::ios::failbit);
      return in;
    }

    in >> cols_value;
    if (!in || (cols_value < 0))
    {
      in.setstate(std::ios::failbit);
      return in;
    }

    rows = static_cast< size_t >(rows_value);
    cols = static_cast< size_t >(cols_value);
    return in;
  }

  std::istream &readMatrixData(std::istream &in, size_t rows, size_t cols, int *data)
  {
    for (size_t i = 0; i < rows * cols; ++i)
    {
      if (!(in >> data[i]))
      {
        break;
      }
    }
    return in;
  }

  void writeMatrix(std::ostream &out, const int *data, size_t rows, size_t cols)
  {
    out << rows << ' ' << cols;
    for (size_t i = 0; i < rows * cols; ++i)
    {
      out << ' ' << data[i];
    }
  }
}
