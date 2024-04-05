#include <algorithm>
#include <iostream>
#include <string.h>
#include <string>
#include <vector>

int main(int argc, char *argv[]) {
  int index = 0;
  bool step = false;
  bool count_mode = false;
  std::string line;
  std::vector<std::string> uniq;
  int counter = 1;
  if (argc > 1 && strcmp(argv[1], "-c") == 0) { // -c mode checker
    count_mode = true;
  }
  while (getline(std::cin, line)) {
    if (!step) { //  for the first statment only
      uniq.push_back(line);
      if (!count_mode) {
        std::cout << uniq[index] << std::endl;
      }
      step = true;
    } else if (uniq[index] == line && step) { // -c mode repeats
      if (count_mode) {
        counter++;
      }
    } else if (uniq[index] != line && step) { //  the main heart of the code
      uniq.push_back(line);
      index++;
      if (count_mode) {
        std::cout << '\t' << counter << " ";
      }
      std::cout << uniq[index - 1] << std::endl;
      counter = 1;
    }
  }
  if (count_mode) {
    std::cout << '\t' << counter << " ";
  }
  std::cout << uniq[index] << std::endl;
  return 0;
}

//    counter.push_back(0);
//    auto finder = std::find(uniq.begin(), uniq.end(), line);
//    if (finder != uniq.end()) {
//      int c_index = (finder - uniq.begin());
//      ++counter[c_index];
//      std::cout << '\t' << counter[(finder - uniq.begin())];
//    }