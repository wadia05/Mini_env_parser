#ifndef HELPERS_FN_H
#define HELPERS_FN_H

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include "../Helpers_FN/GET_NEXT_LINE_42/get_next_line_bonus.h"


char *ft_strjoin (char *str, char *Buffer);
size_t ft_strlen(const char *str);
char *ft_strdup(const char *str);
int	ft_strncmp(const char *s1, const char *s2, size_t n);
char	**ft_split(const char *s, char c);

#endif