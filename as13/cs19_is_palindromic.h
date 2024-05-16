#ifndef as13_is_palindromic_H_
#define as13_is_palindromic_H_
#include <cmath>

namespace cs19 {

template <typename UnsignedInteger>
bool is_palindromic(UnsignedInteger val, bool leading_zero = false) {
  UnsignedInteger size = log10(val) + 1;
  UnsignedInteger first = val % 10;
  UnsignedInteger last = val / (pow(10, size - 1));
  if (leading_zero) {
    if (first == 0) {
      val /= 10;
      leading_zero = false;
      return is_palindromic(val, leading_zero);
    } else {
      return false;
    }
  }
  if (val < 10)  // Base case
    return true;
  if (first == last) {
    int zero_check = val / (pow(10, size - 2));
    if (zero_check % 10 == 0) {
      leading_zero = true;
    }
    val -= (last * pow(10, size - 1));
    val /= 10;
    return is_palindromic(val, leading_zero);
  } else {
    return false;
  }
  return false;
}
}  // namespace cs19

#endif