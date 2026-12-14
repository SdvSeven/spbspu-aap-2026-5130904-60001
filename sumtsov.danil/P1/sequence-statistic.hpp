#ifndef SEQUENCE_STATISTIC_HPP
#define SEQUENCE_STATISTIC_HPP

#include <cstddef>

namespace sumtsov
{
  class SequenceStatistic
  {
  public:
    virtual void operator()(int next) = 0;
    virtual std::size_t operator()() const = 0;
    virtual ~SequenceStatistic() = default;
  };
}

#endif
