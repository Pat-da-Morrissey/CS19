#include <fstream>
#include <iostream>
#include <string.h>
#include <string>
#include <vector>

int main(int argc, char *argv[]) {
  std::string line;
  std::vector<std::string> TAC;
  for (int i = 1; i < argc; i++) {
    std::ifstream file_included(argv[i]);
    while (getline(file_included, line)) {
      TAC.push_back(line);
    }
    for (int k = TAC.size() - 1; k >= 0; --k) {
      std::cout << TAC[k] << '\n';
    }
    TAC = {}; // Question why did this work

  }
  while (getline(std::cin, line)) {
    TAC.push_back(line);
  }
  for (int l = TAC.size() - 1; l >= 0; --l) {
    std::cout << TAC[l] << '\n';
  }
  return 0;
}