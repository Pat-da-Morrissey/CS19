#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA "/srv/datasets/elements"

struct Elements {
  int Element_number;
  char Element_Symbol[2];
  double Element_Mass;
  char Element_Name[24];
  int Element_Location_1;
  int Element_Location_2;
};
void load_element_data(struct Elements **data_transfer, int *Element_list) {
  FILE *Periodic_Table = fopen(DATA, "r");
  size_t element_lines = 118;
  struct Elements *array = malloc(sizeof(struct Elements) * 118);
  for (int i = 0; i < 118; ++i) {
    fscanf(Periodic_Table, "%d\t%s\t%s\t%le\t%d\t%d\n",
           &array[i].Element_number, array[i].Element_Symbol,
           array[i].Element_Name, &array[i].Element_Mass,
           &array[i].Element_Location_1, &array[i].Element_Location_2);
    printf("%d\t%s\t%s\t%le\t%d\t%d\n", array[i].Element_number,
           array[i].Element_Symbol, array[i].Element_Name,
           array[i].Element_Mass, array[i].Element_Location_1,
           array[i].Element_Location_2);
  }
  *data_transfer = array;
  *Element_list = element_lines;
  fclose(Periodic_Table);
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
    char *stripped_input = (char *)malloc(length + 1);
    for (size_t k = 0; k < length; ++k) {
      if (argv[i][k] != '_') {
        stripped_input[j] = argv[i][k];
        j++;
      } else {
        for (size_t q = j + 1; q < length; q++) {
          quantity = argv[i][q];
          element_quantity += (quantity - '0') * pow(10, (length - (q + 1)));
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
    }
    molar_weight +=
        (data_transfer[element_index].Element_Mass * element_quantity);
    free(stripped_input);
  }
  printf("%0.3f\n", molar_weight);
  free(data_transfer);

  FILE *Periodic_Table = fopen("molar_masses.txt", "a");
  for (int z = 1; z < argc; ++z) {
    fprintf(Periodic_Table, "%s", argv[z]);
    if (z != argc - 1) {
      fprintf(Periodic_Table, " ");
    }
  }
  fprintf(Periodic_Table, "\t%0.3f\n", molar_weight);
  fclose(Periodic_Table);
  return 0;
}
