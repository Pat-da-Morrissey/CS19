#include "cs19_integer.h"
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string>

namespace cs19 {

Integer::Integer() {
  number = "0";
  number_index;
}

Integer::Integer(std::string number) {
  default_input = number;
  for (size_t i = number.size() - 1; i < number.size(); --i) {
    number_index.push_back(number[i]);
    if (accepted_num.find(number[i]) == std::string::npos) {
      std::cout << "error insert numbers only! error at: " << i << " "
                << number.size() << '\n';
    }
  }
}

bool Integer::operator<(const Integer &that) const {
  if (this->number_index.size() < that.number_index.size()) {
    return true;
  } else {
    for (int i = this->number_index.size() - 1; i >= 0; --i) {
      if ((this->number_index[i] - '0') < (that.number_index[i] - '0')) {
        return true;
      } else if ((this->number_index[i] - '0') > (that.number_index[i] - '0')) {
        break;
      }
    }
  }
  return false;
}

bool Integer::operator<=(const Integer &that) const {
  if (this->number_index == that.number_index) {
    return true;
  } else {
    return *this < that;
  }
}

bool Integer::operator>(const Integer &that) const { return !(*this < that); }

bool Integer::operator>=(const Integer &that) const {
   if (this->number_index == that.number_index) {
    return true;
  } else {
    return !(*this < that);
  }
}

bool Integer::operator==(const Integer &that) const {
  return (this->number_index == that.number_index);
}

bool Integer::operator!=(const Integer &that) const {
  return (this->number_index != that.number_index);
}

Integer Integer::operator=(const Integer &that) {
  default_input = that.default_input;
  number_index = that.number_index;
  return *this;
}

Integer Integer::operator+(const Integer &that) const {
  int bigger_mumber = 0;
  int sum_int = 0;
  bool carry_over = false;
  std::string return_total;
  std::string total_sum;
  std::string that_num = that.number_index;
  std::string this_sum = this->number_index;
  if (this_sum.size() >= that_num.size()) {
    bigger_mumber = this_sum.size();
    that_num.resize(this_sum.size(), '0');
  } else {
    bigger_mumber = that_num.size();
    this_sum.resize(that_num.size(), '0');
  }
  for (int i = 0; i < bigger_mumber; ++i) {
    sum_int = (this_sum[i] - '0') + (that_num[i] - '0');
    if (carry_over) {
      ++sum_int;
      carry_over = false;
    }
    if (sum_int > 9) {
      sum_int -= 10;
      carry_over = true;
    }
    total_sum += std::to_string(sum_int);
  }
  if (carry_over) {
    ++sum_int;
    total_sum += std::to_string(sum_int);
  }
  for (int i = total_sum.size() - 1; i >= 0; --i) {
    return_total.push_back(total_sum[i]);
  }
  return Integer(return_total);
}

std::ostream &operator<<(std::ostream &stream, const Integer &that) {
  stream << that.default_input;
  return stream;
}

}  // namespace cs19