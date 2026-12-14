#ifndef INCREASING_SEQUENCE_HPP
#define INCREASING_SEQUENCE_HPP

#include <cstddef>
#include "sequence-statistic.hpp"

namespace sumtsov
{
  class IncreasingSequence: public SequenceStatistic
  {
  public:
    IncreasingSequence();
    void operator()(int next) override;
    std::size_t operator()() const override;
  private:
    int prev_value_;
    std::size_t current_run_;
    std::size_t max_run_;
  };
}

#endif
