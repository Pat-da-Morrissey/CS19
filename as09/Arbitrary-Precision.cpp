#include <gmpxx.h>
#include <cassert>
#include <iostream>
#include <string>
#include "cs19_integer.h"
 
int main() {
  // Construction and comparison tests:
  cs19::Integer four("848");
  cs19::Integer eighty_one("858");
  assert(four < eighty_one);  // works
  assert(four <= eighty_one);  // works
  assert(eighty_one > four);  // works
  assert(eighty_one >= four);  // works
  assert(four == cs19::Integer("4"));  // works
  assert(four != eighty_one);  // works
 
  // Addition and string-conversion tests:
  mpz_class control_sum;   // GNU MP class-style integer
  cs19::Integer test_sum;  // cs19::Integer object
  for (std::string input; std::cin >> input;) {
    control_sum = control_sum + mpz_class(input);  // add to the GMP integer
    test_sum = test_sum + cs19::Integer(input);    // add to the CS 19 integer
    std::cout << "C: " << control_sum.get_str() << "\nT: " << test_sum << '\n';
    assert(control_sum.get_str() == std::string(test_sum));  // string representations should match
  }
}