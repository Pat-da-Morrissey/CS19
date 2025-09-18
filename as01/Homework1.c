#include <stdio.h>
#include <string.h>


/**
 * Returns the lowest index in a string where a given character is found.
 *
 * cs19_str_find_char("apple", 'p') == 1
 * cs19_str_find_char("banana", 'x') == -1
 *
 * @param str the string to search
 * @param val the value to find
 * @return the lowest index in `str` where `val` is found, or `-1` if `val` is not found
 */
int cs19_str_find_char(const char *str, char val){ //Done

  int length = strlen(str); 
  int position = -1;
  for(int i = 0; i < length; ++i){
    if(*((str+i)) == val && position != i){ 
      position++; 
    }
  }
  printf("%d", position);

}


char *cs19_str_strip(const char *str, const char *chars){
  int length = strlen(str);
  int length_strip = strlen(chars);
  char *strippedstring = (char*) malloc(length+1);
  int checker = 0;
  int front_match = 0;
  int back_match = 0;

  for(int i = 0; i < length; ++i){ //left
    int should_strip = 0;
    for(int k = 0; k < length_strip; ++k){
      if(str[i] == chars[k]){
        back_match++;
        break;
      }
    }
    if(!should_strip){
      checker++;
    } else {
      strippedstring[i] = str[i];
    }
  }
  strippedstring[200] = '\0';
  printf("%s" , strippedstring);
}


int main() {
  char input1[] = "whiw";
  char tester[] = "w";

  //cs19_str_find_char(input1, *tester);
  //cs19_str_find_str(input1, tester);
  *cs19_str_strip(input1, tester);
}