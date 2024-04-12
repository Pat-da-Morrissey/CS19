#include <fstream>
#include <iostream>
#include <string.h>
#include <string>
#include <vector>

int main(int argc, char *argv[]) {
  char letter;
  int length;
  std::string from = argv[1];
  std::string to = argv[2];
  std::vector<char> input;
  bool c_mode = false;
  bool d_mode = false;
  for (int b = 0; b < argc; ++b) {
    if (strcmp(argv[b], "-d") == 0) {  // -d mode checker
      d_mode = true;
      if (!c_mode) {
        from = argv[b + 1];
        to = argv[b];
      }
    }
    if (strcmp(argv[b], "-c") == 0) {  // -c mode
      c_mode = true;
      std::string compliment;
      from = argv[b + 1];
      if (!d_mode) {
        to = argv[b + 2];
      }
      if (strcmp(argv[b + 1], "-d") == 0) {
        from = argv[3];
        to = argv[2];
      }
      // std::cout << "this is from = " << from << std::endl;
      for (char c = 1; c < 127; ++c) {
        if (from.find(c) == std::string::npos) {
          compliment += c;
        }
      }
      from = compliment;
    }
  }
  // std::cout << "to = " << to << std::endl;
  // std::cout << "from = " << from << std::endl;

  while (std::cin.read(&letter, 1)) {  // translate
    input.push_back(letter);
    length = input.size();
    int length_from = from.size();

    for (int i = 0; i < length; ++i) {
      for (int k = 0; k < length_from; ++k) {
        if (input[i] != from[k]) {
          input[i] = input[i];
        } else if (input[i] == from[k]) {
          if (!c_mode) {
            input[i] = to[k];
          } else if (c_mode) {  // -c mode
            input[i] = to[0];
            break;
          }
        }
      }
    }
  }
  int text_length = length;
  for (int p = 0; p < text_length; ++p) {  // print statments
    if (c_mode && !d_mode) {         // c_mode only
      std::cout << input[p];
    } else if (input[p] != to[0] && d_mode) {  // d_mode but can allow c_mode
      std::cout << input[p];
    } else if (!c_mode && !d_mode) {  // normal mode
      std::cout << input[p];
    }
  }
  return 0;
}