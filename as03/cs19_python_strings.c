#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
 
size_t cs19_str_count_char(const char *str, char val){

  size_t length = strlen(str); 
  size_t counter = 0;
  for (size_t i = 0; i < length; ++i){
    if (*(str+i) == val){
      counter++;
    }
  }
  return counter;
}

/**

 * cs19_str_count_str("aaaaa", "aa") == 2
 */
size_t cs19_str_count_str(const char *str, const char *substr){

  size_t length = strlen(str); 
  size_t length_sub = strlen(substr);
  size_t counter = 0;
  if (length_sub == 0){
    return length + 1;
  }
  for (size_t i = 0; i < length; ++i){
    size_t num_matches = 0;
    for (size_t k = 0; k < length_sub; ++k){
      if (str[i+k] == substr[k]) {
        num_matches++;
      }
    }
    if(num_matches == length_sub){
      counter++;
      i += length_sub -1;
    }
  }
  return counter;
}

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
int cs19_str_find_char(const char *str, char val){
  
  int length = strlen(str); 
  int position = 0;
  for (int i = 0; i < length; ++i){
    if (*((str+i)) == val){
      break;
    }
    position++;
  }
  if (position == length){
    position = -1;
  }
  return position;
}

/**
 * cs19_str_find_str("apple", "pp") == 1
 */
int cs19_str_find_str(const char *str, const char *substr){
  int length = strlen(str); 
  int length_sub = strlen(substr);
  int position = 0;
  if (position == length){
    position = -1;
    return position;
  }
  for (int i = 0; i < length; ++i){
    int nummatches = 0;
    for(int k = 0; k < length_sub; ++k){
      if (str[i+k] == substr[k]){
        nummatches++;
      }
    }
    if(nummatches == length_sub){
      break;
    }
    position++;
  }
  if (position == length){
    position = -1;
  }
  return position;
}

/*
 * strcmp(cs19_str_join("fig", "__"), "f__i__g") == 0
 */
char *cs19_str_join(const char *str, const char *sep){
  int length_str = strlen(str);
  int length_sep = strlen(sep); 
  int length = length_str + (length_str * length_sep) + 1;
  int index = 0;
  char *newerstring = (char*) malloc(length);
  
  for (int i = 0; i < length_str; ++i){
    newerstring[index] = str[i];
    index++;
    if (i != length_str -1){
      for (int k = 0; k < length_sep; ++k){
       newerstring[index] = sep[k];
       index++;
      }
    }
  }
  newerstring[index] = '\0';
  return newerstring;
}

/*
 * strcmp(cs19_str_strip("www.example.com", "cmowz."), "example") == 0
 */
char *cs19_str_strip(const char *str, const char *chars){
  int length = strlen(str);
  int length_strip = strlen(chars);
  char *strippedstring = (char*) malloc(length+1);
  int checker = 0;
  while(str[checker] != '\0'){
    int should_strip = 0;
    for (int i = 0; i < length_strip; ++i){
      if (str[checker] == chars[i]){
        should_strip = 1;
        break;
      }
    }
    if(!should_strip){
      break;}
      checker++;
  }
  if (checker == length){
    strippedstring[0] = '\0';
    return strippedstring;
  }
    int end_checker = length - 1;
    while(end_checker >= 0){
    int should_strip = 0;
    for (int k = 0; k < length_strip; ++k){
      if(str[end_checker] == chars[k]){
        should_strip = 1;
        break;
      }
    }
    if(!should_strip){
      break; }
      end_checker--;
  }

  memcpy(strippedstring, str + checker, end_checker - checker +1);
  strippedstring[end_checker - checker +1] = '\0';
  //printf("%s", strippedstring);
  return strippedstring;
}
/**
 * strcmp(cs19_str_translate("happiness", "aeiou", "xxxxx"), "hxppxnxss") == 0
 */
char *cs19_str_translate(const char *str, const char *from, const char *to){
  int length = strlen(str);
  int length_from = strlen(from);
  
  char *translated = (char*) malloc(length+1);
  if (translated == NULL) {
    return NULL;
  }
  memcpy(translated, str, length);
  for(int i = 0; i < length; ++i){
    for(int k = 0; k < length_from; ++k){
      if (str[i] != from[k]){
        translated[i] = str[i];
      }
      else if (str[i] == from[k]){
        translated[i] = to[k];
        break;
      }
    }
  }
  translated[length] = '\0';
  return translated;
}