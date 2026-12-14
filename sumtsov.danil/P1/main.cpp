#include <iostream>
#include "equal-sequence.hpp"
#include "increasing-sequence.hpp"
#include "sequence-statistic.hpp"

namespace sumtsov
{
  int computeSequenceStats(std::istream & in, SequenceStatistic & eql, SequenceStatistic & inc)
  {
    int value = 0;
    while ((in >> value) && (value != 0))
    {
      eql(value);
      inc(value);
    }
    return in ? 0 : 1;
  }
}

int main()
{
  sumtsov::EqualSequence eql;
  sumtsov::IncreasingSequence inc;
  const int status = sumtsov::computeSequenceStats(std::cin, eql, inc);
  if (status != 0)
  {
    std::cerr << "Error: input is not a valid sequence of integers terminated by zero\n";
    return 1;
  }
  std::cout << eql() << '\n';
  std::cout << inc() << '\n';
  return 0;
}
