#ifndef ENV_PARSE_H
#define ENV_PARSE_H

#define BUFFERSIZE 1024
// Headers
#include <stdio.h> // printf 
#include <unistd.h> // write read open 
#include <fcntl.h> // Open fags
#include <stdlib.h> // exit
#include "../Header/Helpers_FN.h"
#include "../Header/Linkd_list.h"
#include "../Helpers_FN/GET_NEXT_LINE_42/get_next_line_bonus.h"
#include <stdbool.h>


bool env_parse_line(char *RawData);
t_data* LoudEnvFile(char *path);
bool IgnoreLine(const char *RawData);


#endif 
