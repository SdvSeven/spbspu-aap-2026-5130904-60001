#ifndef EQUAL_SEQUENCE_HPP
#define EQUAL_SEQUENCE_HPP

#include <cstddef>
#include "sequence-statistic.hpp"

namespace sumtsov
{
  class EqualSequence: public SequenceStatistic
  {
  public:
    EqualSequence();
    void operator()(int next) override;
    std::size_t operator()() const override;
  private:
    int prev_value_;
    std::size_t current_run_;
    std::size_t max_run_;
  };
}

#endif
