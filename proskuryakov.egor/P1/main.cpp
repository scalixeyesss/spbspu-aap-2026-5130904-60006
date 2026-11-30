#include <cstddef>
#include <iostream>
#include <limits>

namespace proskuryakov {
  const int err_invalid_data = 1;
  const int err_sequence_small = 2;

  class MaxCounter {
  public:
    void nextN(const int n) noexcept
    {
      if (total_count_ < 2) {
        total_count_ += 1;
      }

      if (total_count_ == 1 || n > max_) {
        max_ = n;
        count_max_ = 1;
        overflow_max_ = false;
      } else if (n == max_) {
        if (count_max_ == std::numeric_limits< std::size_t >::max()) {
          overflow_max_ = true;
        }
        count_max_ += 1;
      }
    }

    int print(std::ostream& out, std::ostream& err) const noexcept
    {
      if (total_count_ == 0) {
        err << "Sequence is small!\n";
        return err_sequence_small;
      }

      if (overflow_max_) {
        err << "Overflow error!\n";
        return err_invalid_data;
      } else {
        out << count_max_ << '\n';
      }
      return 0;
    }

  private:
    std::size_t total_count_ = 0;
    std::size_t count_max_ = 0;
    bool overflow_max_ = false;
    int max_ = 0;
  };

  class MinCounter {
  public:
    void nextN(const int n) noexcept
    {
      if (total_count_ < 2) {
        total_count_ += 1;
      }

      if (total_count_ == 1 || n < min_) {
        min_ = n;
        count_min_ = 1;
        overflow_min_ = false;
      } else if (n == min_) {
        if (count_min_ == std::numeric_limits< std::size_t >::max()) {
          overflow_min_ = true;
        }
        count_min_ += 1;
      }
    }

    int print(std::ostream& out, std::ostream& err) const noexcept
    {
      if (total_count_ == 0) {
        err << "Sequence is small!\n";
        return err_sequence_small;
      }

      if (overflow_min_) {
        err << "Overflow error!\n";
        return err_invalid_data;
      } else {
        out << count_min_ << '\n';
      }
      return 0;
    }

  private:
    std::size_t total_count_ = 0;
    std::size_t count_min_ = 0;
    bool overflow_min_ = false;
    int min_ = 0;
  };

  int process(std::istream& in, std::ostream& out, std::ostream& err)
  {
    MaxCounter counter_max;
    MinCounter counter_min;
    int n = 0;
    while (in >> n && n != 0) {
      counter_max.nextN(n);
      counter_min.nextN(n);
    }

    if (!in) {
      err << "Invalid input!\n";
      return err_invalid_data;
    }
    const int max_result = counter_max.print(out, err);
    const int min_result = counter_min.print(out, err);

    if (max_result == err_sequence_small) {
      err << "Sequence is small!\n";
    }
    return max_result != 0 ? max_result : min_result;
  }
}

int main()
{
  return proskuryakov::process(std::cin, std::cout, std::cerr);
}
