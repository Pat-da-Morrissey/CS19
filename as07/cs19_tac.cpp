#include <fstream>
#include <iostream>
#include <string.h>
#include <string>
#include <vector>

int main(int argc, char *argv[]) {
  std::string line;
  std::vector<std::string> TAC;
  for (int i = 1; i < argc; i++) { // if a file was included
    std::ifstream file_included(argv[i]);
    if (file_included) {
      while (getline(file_included, line)) {
        TAC.push_back(line);
      }
      for (int k = TAC.size() - 1; k >= 0; --k) {
        std::cout << TAC[k] << '\n';
      }
      TAC = {}; // Question why did this work
    }
    if (strcmp(argv[i], "-") == 0) {
      while (getline(std::cin, line)) { // stdin
        TAC.push_back(line);
      }
      for (int l = TAC.size() - 1; l >= 0; --l) {
        std::cout << TAC[l] << '\n';
      }
      TAC = {};
    }
  }
  if (argc < 2) {
    while (getline(std::cin, line)) { // stdin
      TAC.push_back(line);
    }
    for (int l = TAC.size() - 1; l >= 0; --l) {
      std::cout << TAC[l] << '\n';
    }
    TAC = {};
  }
  return 0;
}