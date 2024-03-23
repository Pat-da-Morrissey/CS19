#include <cstring>
#include <iostream>

int main(int argc, char *argv[]) {
  if (argc < 1)
    std::cout << "Please input a value";
  u_int8_t Binary_Data;
  unsigned char little_endian = 0, big_endian = 0;
  bool splitter = false;
  size_t index = 0;
  while (fread(&Binary_Data, 1, 1, stdin)) {
    if (splitter == 0) {
      little_endian = (little_endian << 1) | (Binary_Data & 0x01);
      splitter = true;
    } else if (splitter == 1) {
      big_endian = (big_endian << 1) | (Binary_Data & 0x01);
      splitter = false;
    }
    if ((index + 1) % 16 == 0) {
      if (strcmp(argv[1], "little") == 0) {
        if (little_endian == 0) {
          break;
        }
        printf("%c", little_endian);
      } else if (strcmp(argv[1], "big") == 0) {
        if (big_endian == 0) {
          break;
        }
        printf("%c", big_endian);
      }
      little_endian = 0;
      big_endian = 0;
    }
    index++;
  }
  fclose(stdin);
  return 0;
}