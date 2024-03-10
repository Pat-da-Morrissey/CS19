#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#define DATA "/srv/datasets/elements"

struct Elements {
  int Element_number;
  char *Element_Symbol;
  double Element_Mass;
  char *element_name;
  int element_location1;
  int element_location2;

};

void load_element_data(struct Elements **data_transfer){  //Extracts the Data from file

  FILE *periodic_Table = fopen(DATA, "r");
  size_t element_lines = 0;
  char *line_buffer = NULL;
  size_t buffer_size;
  while (getline(&line_buffer, &buffer_size, periodic_Table) != -1){
    ++element_lines;
  }
  free(line_buffer);
  struct Elements *array = malloc(sizeof(struct Elements) * element_lines);

  fseek(periodic_Table, 0, SEEK_SET);
  for(int i = 0; i < element_lines; ++i){
    array[i].Element_Symbol = malloc(element_lines);
    array[i].element_name = malloc(element_lines);
    fscanf(periodic_Table, "%d %s %s %le %d %d\n", &array[i].Element_number, array[i].Element_Symbol, array[i].element_name, &array[i].Element_Mass,
     &array[i].element_location1, &array[i].element_location2);
  }
  *data_transfer = array;
  fclose(periodic_Table);
  //free(array);
}

int main(int argc, char *argv[]){
  struct Elements *data_transfer;
  for(int p = 1; p < argc; ++p){
    printf("%s\n" , argv[p]);
  }
  load_element_data(&data_transfer);

  for(int i = 1; i < argc; ++i) {  //Converts the input and find its element value 
    int length = strlen(argv[i]);
    int j = 0;
    // printf("%d\n", length);
    char *stripped_input = (char*) malloc(length + 1);
    for(int k = 0; k < length; ++k){  //Strip each input down to just it's element 
      if (argv[i][k] != '_'){
       stripped_input[j] = argv[i][k];
       j++;
      } else{ break; }
    }
    stripped_input[j] = '\0';
    printf("%s\n" , stripped_input);
    free(stripped_input);
    for (int l = 0; l < 10; ++l){
      //printf("%s\n" , data_transfer[l].Element_Symbol);
      if (stripped_input == data_transfer[l].Element_Symbol){
       printf("Found Element at %d\n" , l);
       break;
     } else { printf("Didn't Match\n");
       }   
    }
  }
  return 0;
}
