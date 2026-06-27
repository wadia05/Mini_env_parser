#include "../Header/Helpers_FN.h"

size_t ft_strlen(const char *str)
{
    size_t lenght;
    lenght = -1;

    while(str[++lenght] != '\0'){}
    return lenght;
}

// int main()
// {
//     printf("len= %d\n", ft_strlen(""));
//     printf("len= %d\n", ft_strlen("hellso"));
// }