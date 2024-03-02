#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "cs19_python_strings.h"

int main() {
  char input1[] = "   spacious   ";
  char tester[] = " ";
  char converter[] = "";

  //size_t count_char =  cs19_str_count_char(input1, *tester);  // Done
  //size_t str = cs19_str_count_str(input1, tester);
  // int find_char = cs19_str_find_char(input1, *tester);  // Done
  // int find_str = cs19_str_find_str(input1, tester);
  // char *join = cs19_str_join(input1, tester);
  char *strip = cs19_str_strip(input1, tester);
  //char *translate = cs19_str_translate(input1, tester, converter);

  // printf("%ld\n" , count_char);  // Done
  // printf("%ld\n" , str);
  // printf("%d\n" , find_char);  // Done
  // printf("%d\n" , find_str);
  //printf("%s\n" , join);
  printf("%s\n" , strip);
  //printf("%s\n" , translate);
}