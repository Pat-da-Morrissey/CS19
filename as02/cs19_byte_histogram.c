#include <stdio.h>

int main() {
  int RANGE = 256; 
  int ascii = 0;
  int characters[RANGE];
  for (int i = 0; i < RANGE; ++i) {
  characters[i] = ascii;
  ascii++;
  }
  int counter;
  for (int input = getchar(); input != EOF; input = getchar()) {
    counter = input;
    characters[input];
    printf("%d\t %c\n", characters[input], characters[input]);

  }



  for (int i = 0; i < RANGE; ++i){ //Test or something
  //  printf("%d\n" , characters[i]);
  }


}