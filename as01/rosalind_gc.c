#include <stdio.h>
int main() {
  double count = 0.0, total = 0.0;
  for (int input = getchar(); input != EOF; input = getchar()) {
    if (input == 'C' || input == 'G' || input == 'A' || input == 'T') {
      total++;
      if (input == 'C' || input == 'G') {
        count++;
      }
    }
  }
  if (total != 0) {total = (count/total)*100;}
  printf("%f\n", total);
}