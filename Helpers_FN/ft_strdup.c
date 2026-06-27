#include "../Header/Helpers_FN.h"

char *ft_strdup(const char *str)
{
    int i;
    char *str_aloo;

    i = -1;
    str_aloo = malloc (ft_strlen(str) * sizeof(char) + 1);
    if (!str_aloo)
        return NULL;

    while (*(str + ++i))
        *(str_aloo + i) = *(str + i);
    *(str_aloo + i) = '\0';
    
    return str_aloo;
}