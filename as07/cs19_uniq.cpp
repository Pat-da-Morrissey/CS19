#include <iostream>
#include <string.h>
#include <string>
#include <vector>

int main(int argc, char *argv[]) {
  int index = 0;
  std::string line;
  bool step = false;
  std::vector<std::string> uniq;
  while (getline(std::cin, line)) {
    if (!step){
      uniq.push_back(line);
      std::cout << uniq[index] << std::endl;
      step = true;
    }
    else if (uniq[index] != line && step) {
      uniq.push_back(line);
      index++;
      std::cout << uniq[index] << std::endl;
    }
  }
  return 0;
}