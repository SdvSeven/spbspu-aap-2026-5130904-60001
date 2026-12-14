#include "matrix-variants.hpp"

#include <new>

namespace sumtsov
{
  size_t countSaddlePoints(const int *data, size_t rows, size_t cols)
  {
    if ((rows == 0) || (cols == 0))
    {
      return 0;
    }

    int *row_min = nullptr;
    int *col_max = nullptr;

    try
    {
      row_min = new int[rows];
      col_max = new int[cols];
    }
    catch (const std::bad_alloc &)
    {
      delete[] row_min;
      delete[] col_max;
      throw;
    }

    for (size_t i = 0; i < rows; ++i)
    {
      row_min[i] = data[i * cols];
      for (size_t j = 1; j < cols; ++j)
      {
        const int value = data[i * cols + j];
        if (value < row_min[i])
        {
          row_min[i] = value;
        }
      }
    }

    for (size_t j = 0; j < cols; ++j)
    {
      col_max[j] = data[j];
      for (size_t i = 1; i < rows; ++i)
      {
        const int value = data[i * cols + j];
        if (value > col_max[j])
        {
          col_max[j] = value;
        }
      }
    }

    size_t count = 0;
    for (size_t i = 0; i < rows; ++i)
    {
      for (size_t j = 0; j < cols; ++j)
      {
        const int value = data[i * cols + j];
        if ((value == row_min[i]) && (value == col_max[j]))
        {
          ++count;
        }
      }
    }

    delete[] row_min;
    delete[] col_max;

    return count;
  }

  size_t minOf(size_t a, size_t b)
  {
    return (a < b) ? a : b;
  }

  void buildTopLeftSquare(const int *data, size_t cols, size_t n, int *square)
  {
    for (size_t i = 0; i < n; ++i)
    {
      for (size_t j = 0; j < n; ++j)
      {
        square[i * n + j] = data[i * cols + j];
      }
    }
  }

  void transformSpiralTopLeftClockwise(int *square, size_t n)
  {
    if (n == 0)
    {
      return;
    }

    size_t top = 0;
    size_t bottom = n - 1;
    size_t left = 0;
    size_t right = n - 1;
    size_t step = 1;
    const size_t side = n;

    while ((top <= bottom) && (left <= right))
    {
      for (size_t col = left; col <= right; ++col)
      {
        square[top * side + col] -= static_cast< int >(step);
        ++step;
      }
      ++top;

      if (top > bottom)
      {
        break;
      }

      for (size_t row = top; row <= bottom; ++row)
      {
        square[row * side + right] -= static_cast< int >(step);
        ++step;
      }

      if (right == left)
      {
        break;
      }
      --right;

      if (left > right)
      {
        break;
      }

      for (size_t col = right + 1; col-- > left;)
      {
        square[bottom * side + col] -= static_cast< int >(step);
        ++step;
      }

      if (bottom == top)
      {
        break;
      }
      --bottom;

      for (size_t row = bottom + 1; row-- > top;)
      {
        square[row * side + left] -= static_cast< int >(step);
        ++step;
      }

      ++left;
    }
  }
}
