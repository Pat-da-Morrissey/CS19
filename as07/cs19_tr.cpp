#include <fstream>
#include <iostream>
#include <string.h>
#include <string>
#include <vector>

int main(int argc, char *argv[]) {
  std::string from = argv[1];
  std::string to = argv[2];
  std::string line;
  // if (strcmp(argv[1], "-d") == 0) { // -d mode
  //   to = {};
  //   from = argv[2];
  //   for (int j = 0; j < to.size(); ++j) {
  //     to += " ";
  //   }
  // }
  for (int b = 0; b < argc; ++b) {
    if (strcmp(argv[b], "-c") == 0) { // -c mode
      // std::string compliment = argv[b + 1];
      // to = argv[b + 2];
      std::string compliment;
      for (char c = 1; c < 127; ++c) {
        if (from.find(c) == std::string::npos) {
          compliment += c;
        }
      }
      from = compliment;
      std::cout << compliment << " " << to << std::endl;
    }
  }
  while (getline(std::cin, line)) { // translate
    int length = line.size();
    int length_from = from.size();

    for (int i = 0; i < length; ++i) {
      for (int k = 0; k < length_from; ++k) {
        if (line[i] != from[k]) {
          line[i] = line[i];
        } else if (line[i] == from[k]) {
          if (strcmp(argv[1], "-d") == 0) { // -d mode
            line.erase(i, 1);
          } else {
          line[i] = to[k];
          break;
        }
      }
    }
  }
  std::cout << line << '\n';
}
return 0;
}