#include <stdio.h>
#include <ctype.h>
int main() {
  int RANGE = 256;
  int characters[RANGE];
  for (int i = 0; i < RANGE; ++i) {
  characters[i] = 0;
  }
  double counter = 0;
  for (int input = getchar(); input != EOF; input = getchar()) {
    counter++;
    characters[input] += 1;
  }
  for (int i = 0; i < RANGE; ++i) {
    double count = (characters[i]/counter)*100;
    if (characters[i] > 0) {
      if (isprint(i)){ printf("%d\t %c\t %d\t %.2f%%\t", i, i, characters[i], count); }
      else { printf("%d\t _\t %d\t %.2f%%\t", i, characters[i], count); 
      }
      for (int k = 0; k < count-1; ++k){ printf("%c", '*'); }
      printf("\n");
    }
  }
}