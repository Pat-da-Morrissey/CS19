#include <stdio.h>

int main() {
  int RANGE = 256; 
  int characters[RANGE];
  //for (int i = 0; i < RANGE; ++i) {
  //characters[i];
  //}
  int counter;
  for (int input = getchar(); input != EOF; input = getchar()) {
    counter++;
    characters[input] = characters[input] + 1;
    printf("%d\t %c\n", characters[input], characters[input]);

  }



  for (int i = 0; i < RANGE; ++i){ //Test or something
  //  printf("%d\n" , characters[i]);
  }


}