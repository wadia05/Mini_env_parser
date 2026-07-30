#include "../Header/Env_parse.h"

t_data* LoudEnvFile(char *path)
{
    int fd;
    // ssize_t readbyt;    
    // char bufferRead[BUFFERSIZE];
    char *env_raw;
    
    fd = open(path, O_RDONLY);
    if (fd == -1)
    {
        perror("Feiled to open file");
        exit(1);
    }
    
    // while ((readbyt = read(fd, bufferRead, BUFFERSIZE)) > 0)
    // {
        
    //     char *tmp = ft_strjoin(env_raw , bufferRead);
    //     if (!tmp)
    //     {
    //         perror("Empty values");
    //         close(fd);
    //         exit(1);
    //     }
    //     free (env_raw);
    //     env_raw = tmp;
    // }
    while ((env_raw = get_next_line(fd)) != NULL)
    {
        if (IgnoreLine(env_raw) == true)
        {
            env_parse_line(env_raw);
        }   
            // write (1, "ignore\n" ,7 );
        // else 
            // printf ("%s", env_raw);
    }

    // if (readbyt < 0)
    // {
    //     perror("Feiled to read file");
    //     exit(1);
    // }
    if (close(fd) == -1)
    {
        perror("Feiled to close file");
        exit(1);
    }
    return NULL;
}