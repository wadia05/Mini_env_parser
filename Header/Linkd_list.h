#ifndef LINKD_LIST_H
#define LINKD_LIST_H

#define BUFFERSIZE 1024
// Headers

#include "../Header/Helpers_FN.h"

#include <stdlib.h>
#include <stdbool.h>

typedef struct s_data
{
	void			*Key;
    void            *Value;
	struct s_data	*next; // move forword
	struct s_data 	*prev; //  move backword
}					t_data;

void Print_list(t_data *H_List);
void AddToList(t_data **H_List, char *key, char *value);
void CleanList(t_data **H_list);
char* FindByKey(t_data *H_list, char *Key);
bool IsDuplicated(t_data *H_list, char *Key);


#endif 
