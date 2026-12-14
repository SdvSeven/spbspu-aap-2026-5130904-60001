#include "increasing-sequence.hpp"
#include <cstddef>

sumtsov::IncreasingSequence::IncreasingSequence():
  prev_value_(0),
  current_run_(0),
  max_run_(0)
{}

void sumtsov::IncreasingSequence::operator()(int next)
{
  if (current_run_ != 0 && next >= prev_value_)
  {
    ++current_run_;
  }
  else
  {
    current_run_ = 1;
  }
  if (current_run_ > max_run_)
  {
    max_run_ = current_run_;
  }
  prev_value_ = next;
}

std::size_t sumtsov::IncreasingSequence::operator()() const
{
  return max_run_;
}
