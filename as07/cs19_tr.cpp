#include <fstream>
#include <iostream>
#include <string.h>
#include <string>
#include <vector>

int main(int argc, char *argv[]) {
  char* letter;
  int length;
  std::string from = argv[1];
  std::string to = argv[2];
  std::vector<std::string> input;
  bool c_mode = false;
  bool d_mode = false;
  //  if (strcmp(argv[1], "-d") == 0) { // -d mode
  //   to = {};
  //   from = argv[2];
  //   for (int j = 0; j < to.size(); ++j) {
  //     to += " ";
  //   }
  //  }
  for (int b = 0; b < argc; ++b) {
    if (strcmp(argv[b], "-c") == 0) {  // -c mode
      c_mode = true;
      std::string compliment;
      from = argv[b + 1];
      to = argv[b + 2];
      for (char c = 1; c < 127; ++c) {
        if (from.find(c) == std::string::npos) {
          compliment += c;
        }
      }
      from = compliment;
    }
  }
  while (std::cin.read(letter, 1)) {  // translate
    input.push_back(letter);
    length = input.size();
    int length_from = from.size();

    for (int i = 0; i < length; ++i) {
      for (int k = 0; k < length_from; ++k) {
        if (input[i][0] != from[k]) {
          input[i] = input[i];
        } else if (input[i][0] == from[k]) {
          if (!c_mode) {
            input[i] = to[k];
          } else if (c_mode) {  // -c mode
            input[i] = to[k];
          }
          break;
        }
      }
    }
  }
  for (int p = 0; p < length; ++p) {
    std::cout << input[p];
  }
  return 0;
}