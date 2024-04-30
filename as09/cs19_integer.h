#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#ifndef header
#define header

namespace cs19 {
class Integer {

public:

  Integer();
  Integer(std::string number);
  operator std::string() const { return default_input; }
  bool operator<(const Integer &that) const;
  bool operator<=(const Integer &that) const;
  bool operator>(const Integer &that) const;
  bool operator>=(const Integer &that) const;
  bool operator==(const Integer &that) const;
  bool operator!=(const Integer &that) const;
  Integer operator+(const Integer &that) const;
  friend std::ostream &operator<<(std::ostream &stream, const Integer &that);

private:

  std::string accepted_num = "0123456789";
  std::string number;
  std::string number_index;
  std::string default_input;
};

}  // namespace cs19
#endif