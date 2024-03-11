#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define DATA "/srv/datasets/elements"

struct Elements {
  int Element_number;
  char *Element_Symbol;
  double Element_Mass;
  char *element_name;
  int element_location1;
  int element_location2;

};

void load_element_data(struct Elements **data_transfer, int Element_list){  //Extracts the Data from file
  FILE *periodic_Table = fopen(DATA, "r");
  size_t element_lines = 0;
  char *line_buffer = NULL;
  size_t buffer_size;
  while (getline(&line_buffer, &buffer_size, periodic_Table) != -1){
    ++element_lines;
  }
  Element_list = element_lines;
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
  int Element_list = 0;
  double molar_weight = 0;
  struct Elements *data_transfer;
  load_element_data(&data_transfer, Element_list);

  for(int i = 1; i < argc; ++i) {  //Converts the input and find its element value 
    int length = strlen(argv[i]);
    int j = 0;
    int element_index = 0;
    int element_quantity = 0;
    char quantity;
    char *stripped_input = (char*) malloc(length + 1);
    for(int k = 0; k < length; ++k){  //Strip each input down to just it's element 
      if (argv[i][k] != '_'){
        stripped_input[j] = argv[i][k];
        j++;
      } else{
        for (int q = j + 1; q < length; q++){
          quantity = argv[i][q];
          element_quantity += (quantity - '0') * pow(10, (length - (q+1)));
        }
        break;
      }
    }
    stripped_input[j] = '\0';
    if (strlen(stripped_input) == length){
      element_quantity = 1;
    }
    printf("%s\n" , stripped_input);
    for (int l = 0; l < 118; ++l){    //Looks up the element on the data list and find it's weight
      if (strcmp(stripped_input, data_transfer[l].Element_Symbol) == 0 ){
        printf("Found Element #%d\n" , l);
        element_index = l;
        break;
      } else { 
        element_index = -1;
      }   
    }
    if(element_index == -1){
      printf("Element doens't exit\n");
      break;
    }
    printf("%f %d\n" , data_transfer[element_index].Element_Mass, element_quantity);
    molar_weight += (data_transfer[element_index].Element_Mass * element_quantity);
    free(stripped_input);
  }
  printf("%0.3f\n" , molar_weight);
  return 0;
}
