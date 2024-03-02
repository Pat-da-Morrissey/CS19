#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
 
/**
 * Returns the number of occurrences of a given character in a string.
 *
 * cs19_str_count_char("banana", 'a') == 3
 * cs19_str_count_char("banana", 'x') == 0
 *
 * @param str the string to search
 * @param val the value to count
 * @return the number of occurrences of `val` in `str`
 */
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
 * Returns the number of non-overlapping occurrences a substring within a string.
 *
 * cs19_str_count_str("apple", "pp") == 1
 * cs19_str_count_str("aaaaa", "aa") == 2
 * cs19_str_count_str("apple", "banana") == 0
 * cs19_str_count_str("fig", "") == 4
 *
 * @param str the string to search
 * @param substr the substring to find
 * @return the number of occurrences of `substr` in `str`
 */
size_t cs19_str_count_str(const char *str, const char *substr){

  size_t length = strlen(str); 
  size_t length_sub = strlen(substr);
  size_t counter = 0;

  for (size_t i = 0; i < length; ++i){
    size_t num_matches = 0;
    for(size_t k = 0; k < length_sub; ++k){
      // printf("Comparing %c and %c \n.", *(str+i+k), *(substr + k) );
      // printf("Comparing %c and %c. \n", str[i], substr[k] );
      if (str[i+k] == substr[k]) {
        num_matches++;
      }
    }
    if(num_matches == length_sub){
      counter++;
      i += length_sub -1;
    }
  }
  if (strlen(substr) == 0){
    counter = length + 1;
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
 * Returns the lowest index in a string where a given substring is found.
 *
 * cs19_str_find_str("apple", "pp") == 1
 * cs19_str_find_str("aaaaa", "aa") == 0
 * cs19_str_find_str("apple", "banana") == -1
 * cs19_str_find_str("fig", "") == 0
 *
 * @param str the string to search
 * @param substr the substring to find
 * @return the lowest index in `str` where `subtr` is found, or `-1` if `val` is not found
 */
int cs19_str_find_str(const char *str, const char *substr){

  int length = strlen(str); 
  int length_sub = strlen(substr);
  int counter = 0;
  int position = 0;
  for (int i = 0; i < length; ++i){
    for(int k = 0; k < length_sub; ++k){
      if (*((str + i)) == *(substr + k)){
        counter++;
      }
      position++;
      if(counter == position){
        break;
      }
    }
  }
  if (position == length){
    position = -1;
  }
  return position;
}

/**
 * Returns a newly heap-allocated string which is the concatenation of the characters in another
 * string, with a separator string inserted between each character.
 *
 * strcmp(cs19_str_join("apple", "/"), "a/p/p/l/e") == 0
 * strcmp(cs19_str_join("fig", "__"), "f__i__g") == 0
 * strcmp(cs19_str_join("", "banana"), "") == 0
 *
 * @param str a string to start with
 * @param sep the separator string to be placed between each character from `str` in the output
 * @return a newly heap-allocated string containing the concatenation of each character in `str`,
 *         with the entirety of `sep` between each character. It is the caller's responsibility to
 *         free this string.
 */
char *cs19_str_join(const char *str, const char *sep){
  int length_str = strlen(str);
  int length_sep = strlen(sep); 
  int length = length_str + (length_str * length_sep);
  //int length = strlen(str) + strlen(sep) * (strlen(str) - 1);
  int index = 0;
  //printf("%d" , length);
  char *newerstring = (char*) malloc(length+1);

  for (int i = 0; i < length; ++i){
    newerstring[index] = str[i];
    index++;
    if (index != length -1){
      for (int k = 0; k < length_sep; ++k){
       newerstring[index] = sep[k];
       index++;
      }
    }
  }
  newerstring[length + 1] = '\0';
  return newerstring;
}

/**
 * Returns a newly heap-allocated string which contains the contents of a given string with certain
 * leading and trailing characters removed.
 *
 * strcmp(cs19_str_strip("   spacious   ", " "), "spacious") == 0
 * strcmp(cs19_str_strip("www.example.com", "cmowz."), "example") == 0
 *
 * @param str a string to start with
 * @param chars a set of values to strip from either end of `str`
 * @return a newly heap-allocated copy of `str` with all values in `chars` removed from both ends.
 *         It is the caller's responsibility to free this string.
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
    if (!should_strip){
      break;
      checker++;
    }
  }
  // int end_checker = length - 1;
  // while(end_checker >= 0){
  //   int should_strip = 0;
  //   for (int k = 0; k < length_strip; ++k){
  //     if (str[end_checker] == chars[k]){
  //       should_strip = 1;
  //       break;
  //     }
  //   }
  //   if (!should_strip){
  //     break;
  //     end_checker--;
  //   }
  // }
  memcpy(strippedstring, str + checker, end_checker - checker +1);
  strippedstring[end_checker - checker +1] = '\0';
  return strippedstring;
}
 
/**
 * Returns a newly heap-allocated string which contains the contents of a given string with certain
 * characters translated to other characters.
 *
 * strcmp(cs19_str_translate("happiness", "aeiou", "xxxxx"), "hxppxnxss") == 0
 * strcmp(cs19_str_translate("apple", "aple", "lmon"), "lmmon") == 0
 *
 * @param str a string to start with
 * @param from a string of characters to replace
 * @param to a string of characters (of the same length as `from`) with which to replace the
 *           characters in `from`
 * @return a newly heap-allocated copy of `str` with all values in `from` replaced with the
 *         characters in `to` at the same index. It is the caller's responsibility to
 *         free this string.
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