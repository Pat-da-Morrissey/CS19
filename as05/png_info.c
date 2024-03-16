#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
  if (argc <= 1) {
    printf("Error no file dected!\n");
    return 1;
  }
  FILE *PNG = fopen(argv[1] , "rb");
  char buffer[4];
  fseek(PNG, 8, SEEK_SET);

  while (fread(buffer, 1, 4, PNG) != 0) {
    buffer[4] = 0;
    int length = ((buffer[0] & 0xFF) << 24) | ((buffer[1] & 0xFF) << 16)
     |((buffer[2] & 0xFF) << 8) | ((buffer[3] & 0xFF));
    size_t Chunk_type = fread(buffer, 1, 4, PNG);  // Moves over to the chunk type
    if (Chunk_type > 1) {
      printf("%c%c%c%c (%d)\n", buffer[0], buffer[1], buffer[2], buffer[3], length);
      fseek(PNG, length + 4, SEEK_CUR);  // Skips the Chunk Data and the CRC
    }
  }
  fclose(PNG);
}