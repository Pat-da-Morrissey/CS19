#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "cs19_python_strings.h"

int main(int argc, char *argv[]) {
  if(argc > 0){
  char *input1 = argv[1];
  char *input2 = argv[2];
  
  char *input = NULL;
  size_t n = 0;

  while (getline(&input, &n, stdin) != -1) {
    char *tr = cs19_str_translate(input, input1, input2);
    printf("%s", tr);
    free(tr);
  }
    free(input);
  }
}