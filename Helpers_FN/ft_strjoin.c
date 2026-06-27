#include "../Header/Helpers_FN.h"


char *ft_strjoin (char *str, char *Buffer)
{
    char *str_alo;
    int i;
    int j;

    if (!str && !Buffer)
        return  NULL;
    if (!str)
        return ft_strdup(Buffer);
    if (!Buffer)
        return ft_strdup(str);
    
    str_alo = malloc (sizeof(char) * (ft_strlen(str) + ft_strlen(Buffer) + 1));
    if (!str_alo)
        return NULL;

    i = -1;
    while (*(str + ++i))
        *(str_alo + i) = *(str + i);
    j = -1;
    while (*(Buffer + ++j))
        *(str_alo + i + j) = *(Buffer + j);
    *(str_alo + i + j) = '\0';

    return str_alo;
}