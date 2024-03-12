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
  char *Element_Name;
  int Element_Location_1;
  int Element_Location_2;
};
void load_element_data(struct Elements **data_transfer, int *Element_list) {
  FILE *Periodic_Table = fopen(DATA, "r");
  size_t element_lines = 0;
  char *line_buffer = NULL;
  size_t buffer_size;
  while (getline(&line_buffer, &buffer_size, Periodic_Table) != -1) {
    ++element_lines;
  }
  *Element_list = element_lines;
  free(line_buffer);
  struct Elements *array = malloc(sizeof(struct Elements) * element_lines);
  fseek(Periodic_Table, 0, SEEK_SET);
  for (size_t i = 0; i < element_lines; ++i) {
    array[i].Element_Symbol = malloc(element_lines);
    array[i].Element_Name = malloc(element_lines);
    fscanf(Periodic_Table, "%d\t%s\t%s\t%le\t%d\t%d\n", &array[i].Element_number,
    array[i].Element_Symbol, array[i].Element_Name, &array[i].Element_Mass,
     &array[i].Element_Location_1, &array[i].Element_Location_2);
  }
  fclose(Periodic_Table);
  *data_transfer = array;
}

int main(int argc, char *argv[]) {
  int Element_list = 0;
  double molar_weight = 0;
  struct Elements *data_transfer;
  load_element_data(&data_transfer, &Element_list);
  for (int i = 1; i < argc; ++i) {
    size_t length = strlen(argv[i]);
    int j = 0;
    int element_index = 0;
    int element_quantity = 0;
    char quantity;
    char *stripped_input = (char*) malloc(length + 1);
    for (size_t k = 0; k < length; ++k) {
      if (argv[i][k] != '_') {
        stripped_input[j] = argv[i][k];
        j++;
      } else {
        for (size_t q = j + 1; q < length; q++) {
          quantity = argv[i][q];
          element_quantity += (quantity - '0') * pow(10, (length - (q+1)));
        }
        break;
      }
    }
    stripped_input[j] = '\0';
    if (strlen(stripped_input) == length) {
      element_quantity = 1;
    }
    for (int l = 0; l < Element_list; ++l) {
      if (strcmp(stripped_input, data_transfer[l].Element_Symbol) == 0) {
        element_index = l;
        break;
      } else {
        element_index = -1;
      }
    }
    if (element_index == -1) {
      printf("Element doens't exit\n");
      break;
    }
    molar_weight += (data_transfer[element_index].Element_Mass * element_quantity);
    free(stripped_input);
  }
  printf("%0.3f\n" , molar_weight);
  for (int i = 0; i < Element_list; ++i) {
    free(data_transfer[i].Element_Symbol);
    free(data_transfer[i].Element_Name);
  }
  free(data_transfer);
  return 0;
}
