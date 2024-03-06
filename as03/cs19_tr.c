#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "cs19_python_strings.h"

int main(int argc, char *argv[]) {

  char *input1 = argv[1];
  char *input2 = argv[2];
  char *input = NULL;
  size_t n = 0;

  while( getline(&input, &n, stdin) != -1){
    char *tr = cs19_str_translate(input, input1, input2);
    printf("%s", tr);
    free(tr);
  }
    free(input);

  // char test1[] = "whiw";
  // char tester[] = "whi";
  // char converter[] = "";

  // size_t count_char =  cs19_str_count_char(input1, *tester);  // Done
  // size_t str = cs19_str_count_str(input1, tester);
  // int find_char = cs19_str_find_char(input1, *tester);  // Done
  // int find_str = cs19_str_find_str(input1, tester);
  // char *join = cs19_str_join(input1, tester);
  // char *strip = cs19_str_strip(input1, tester);
  // char *translate = cs19_str_translate(input1, tester, converter);

  // printf("%ld\n" , count_char);  // Done
  // printf("%ld\n" , str);
  // printf("%d\n" , find_char);  // Done
  // printf("%d\n" , find_str);
  // printf("%s\n" , join);
  // printf("%d\n" , strcmp("f_i_g" , join));
  // free(join);
  // printf("%s\n" , strip);
  // free(strip);
  // printf("%s\n" , translate);
}