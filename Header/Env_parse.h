#ifndef ENV_PARSE_H
#define ENV_PARSE_H

#define BUFFERSIZE 1024
// Headers
#include <stdio.h> // printf 
#include <unistd.h> // write read open 
#include <fcntl.h> // Open fags
#include <stdlib.h> // exit
#include "../Header/Helpers_FN.h"
#include "../Helpers_FN/GET_NEXT_LINE_42/get_next_line_bonus.h"


typedef struct s_data
{
	void			*Key;
    void            *Value;
	struct s_data	*next;
}					t_data;

void env_parse_stub(void);
t_data* LoudEnvFile(char *path);


#endif 
