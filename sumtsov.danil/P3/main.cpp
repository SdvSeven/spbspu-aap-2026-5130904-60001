#include <cerrno>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <new>

#include "matrix-utils.hpp"
#include "matrix-variants.hpp"

namespace sumtsov
{

  bool parseNonNegativeInt(const char *text, long long &value)
  {
    if ((text == nullptr) || (*text == '\0'))
    {
      return false;
    }

    char *end = nullptr;
    errno = 0;
    const long long parsed = std::strtoll(text, &end, 10);

    if ((end == text) || (*end != '\0') || (errno == ERANGE) || (parsed < 0))
    {
      return false;
    }

    value = parsed;
    return true;
  }

}

int main(int argc, char *argv[])
{
  if (argc != 4)
  {
    std::cerr << "Error: expected 3 arguments: num input output\n";
    return 1;
  }

  long long num_value = 0;
  if (!sumtsov::parseNonNegativeInt(argv[1], num_value) || ((num_value != 1) && (num_value != 2)))
  {
    std::cerr << "Error: first argument must be 1 or 2\n";
    return 1;
  }

  std::ifstream input(argv[2]);
  if (!input)
  {
    std::cerr << "Error: cannot open input file\n";
    return 2;
  }

  size_t rows = 0;
  size_t cols = 0;
  if (!sumtsov::readMatrixHeader(input, rows, cols))
  {
    std::cerr << "Error: input file does not contain a valid matrix\n";
    return 2;
  }

  const size_t max_fixed_elements = 10000;
  int fixed_data[max_fixed_elements];
  int *dynamic_data = nullptr;
  int *data = nullptr;

  if (num_value == 1)
  {
    if (rows * cols > max_fixed_elements)
    {
      std::cerr << "Error: matrix is too large for fixed storage\n";
      return 2;
    }
    data = fixed_data;
  }
  else
  {
    try
    {
      dynamic_data = new int[rows * cols];
    }
    catch (const std::bad_alloc &)
    {
      std::cerr << "Error: failed to allocate memory\n";
      return 2;
    }
    data = dynamic_data;
  }

  if (!sumtsov::readMatrixData(input, rows, cols, data))
  {
    std::cerr << "Error: input file does not contain a valid matrix\n";
    delete[] dynamic_data;
    return 2;
  }

  size_t saddle_count = 0;
  const size_t square_size = sumtsov::minOf(rows, cols);
  int *square = nullptr;

  try
  {
    saddle_count = sumtsov::countSaddlePoints(data, rows, cols);
    square = new int[square_size * square_size];
  }
  catch (const std::bad_alloc &)
  {
    std::cerr << "Error: failed to allocate memory\n";
    delete[] dynamic_data;
    return 2;
  }

  sumtsov::buildTopLeftSquare(data, cols, square_size, square);
  sumtsov::transformSpiralTopLeftClockwise(square, square_size);

  std::ofstream output(argv[3]);
  if (!output)
  {
    std::cerr << "Error: cannot open output file\n";
    delete[] dynamic_data;
    delete[] square;
    return 2;
  }

  output << saddle_count << '\n';
  sumtsov::writeMatrix(output, square, square_size, square_size);
  output << '\n';

  delete[] dynamic_data;
  delete[] square;

  return 0;
}
