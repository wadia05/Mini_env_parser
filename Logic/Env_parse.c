#include "../Header/Env_parse.h"

bool env_parse_line(char *RawData) 
{
    int i = -1;
   char **splited_line = ft_split (RawData , '=');
   while (splited_line[++i] != NULL)
   {
        printf("%s --->>\n", splited_line[i]);
   }
   
    return true;
}
