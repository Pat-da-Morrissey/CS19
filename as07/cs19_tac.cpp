#include <fstream>
#include <iostream>
#include <string.h>
#include <string>
#include <vector>

int main(int argc, char *argv[]) {
  std::string line;
  std::vector<std::string> TAC;
  std::ifstream file_included(argv[1]);


  for (int i = 1; i < argc; ++i) {
    std::ifstream file_included(argv[1]);
    while (getline(file_included, line)) {
      TAC.push_back(line);
    }
    for (int i = TAC.size() - 1; i >= 0; --i) {
      std::cout << TAC[i] << '\n';
    }
  }
  if (!file_included) { // Not using a file
    while (getline(std::cin, line)) {
      TAC.push_back(line);
    }
    for (int i = TAC.size() - 1; i >= 0; --i) {
      std::cout << TAC[i] << '\n';
    }
  }
  return 0;
}