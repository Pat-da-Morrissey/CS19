#ifndef CS19_PYTHON_STRINGS_H_
#define CS19_PYTHON_STRINGS_H_
 
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

size_t cs19_str_count_char(const char *str, char val);
size_t cs19_str_count_str(const char *str, const char *substr);
int cs19_str_find_char(const char *str, char val);
int cs19_str_find_str(const char *str, const char *substr);
char *cs19_str_join(const char *str, const char *sep);
char *cs19_str_strip(const char *str, const char *chars);
char *cs19_str_translate(const char *str, const char *from, const char *to);
 
#endif