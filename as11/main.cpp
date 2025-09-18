#include "cs19_linked_list.h"
#include <iostream>

int main() {
  cs19::LinkedList<char> list;
  for (auto c : std::string("hello"))
    list.push_back(c);
  std::cout << list << '\n';
  cs19::LinkedList<char> copy;
  cs19::LinkedList<char> other(list);

  // }
  // list.pop_back(); // Done
  // list.pop_front();  // Done
  // list.resize(9);  // Done
  // list.resize(1, '3'); // Done
  // list.clear(); // Done
  // list.push_back('h');
  list.remove('h');  // Done
  // list.pop_back();  // Done
  // list.reverse(); // Done

  // std::cout << copy << '\n';
  std::cout << list << '\n';
}