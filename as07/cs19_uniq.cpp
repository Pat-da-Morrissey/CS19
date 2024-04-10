#include <algorithm>
#include <iostream>
#include <string.h>
#include <string>
#include <vector>
#include <iomanip>


int main(int argc, char *argv[]) {
  int index = 0;
  int counter = 1;
  bool notStart = false;
  bool count_mode = false;
  std::string line;
  std::vector<std::string> uniq;
  if (argc > 1 && strcmp(argv[1], "-c") == 0) {  // -c mode checker
    count_mode = true;
  }
  while (getline(std::cin, line)) {
    if (!notStart) {  // for the first statment only
      uniq.push_back(line);
      if (!count_mode){
        std::cout << uniq[index] << std::endl;
      }
      notStart = true;
    } else if (uniq[index] == line && notStart) {  // -c mode repeats
      if (count_mode) {
        counter++;
      }
    } else if (uniq[index] != line && notStart) {  //  the main heart of the code
      uniq.push_back(line);
      index++;
      if (count_mode) {
        std::cout << std::setw(7) << counter << " ";
      }
      std::cout << uniq[index - 1] << std::endl;
      counter = 1;
    }
  }
  // if (index < 1) {  // special case if theirs one statement
  //   std::cout << uniq[index] << std::endl;
  // }
  if (index > 1) {  // special case for the last statment
    if (count_mode) {
      std::cout << std::setw(7) << counter << " ";
      std::cout << uniq[index] << std::endl;
    } else if (!count_mode) {
    std::cout << uniq[index] << std::endl;
    }
  }
  return 0;
}