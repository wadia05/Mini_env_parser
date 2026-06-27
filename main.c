#include "./Header/Env_parse.h"

int main (int ac , char **av)
{
    //  char *Raw_Data;
    // t_data *Node_Head;
    if (ac != 2)
      exit (1);
    LoudEnvFile(av[1]);
    // printf(" %s ",Raw_Data);
    // printf ("%s\n" , av[1]);
    
    return 0;
}