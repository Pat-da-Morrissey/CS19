#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>

#define DATA "/srv/datasets/elements"

struct Elements {
  int Element_number;
  char Element_Symbol;
  double Element_Mass;


};

void load_element_data(){ //idk ) {

  FILE *periodic_Table = fopen(DATA, "r");
  size_t *element_lines = 0;
  char *line_buffer = NULL;
  size_t buffer_size;  
  while (getline(&line_buffer, &buffer_size, periodic_Table) >= 0){
    ++element_lines;
  }
  free(line_buffer);
  printf("%ln\n" , element_lines);
  

}

int main(){
  load_element_data();
}
