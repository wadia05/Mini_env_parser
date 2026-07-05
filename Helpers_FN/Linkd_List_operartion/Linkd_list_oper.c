#include "../../Header/Linkd_list.h"


void AddToList(t_data **H_list, char *key, char *value)
{
    t_data *tmp;
    t_data *new_node;

    new_node = malloc(sizeof(t_data));
    if (!new_node)
        return;

    new_node->Key = ft_strdup(key);
    new_node->Value = ft_strdup(value);
    new_node->next = NULL;
    new_node->prev = NULL;

    // Empty list
    if (*H_list == NULL)
    {
        *H_list = new_node;
        return;
    }

    // Find the last node
    tmp = *H_list;
    while (tmp->next != NULL)
        tmp = tmp->next;

    // Append the new node
    tmp->next = new_node;
    new_node->prev = tmp;
}


void CleanList(t_data **H_list)
{
    t_data *tmp;
    t_data *curr;
    if (*H_list == NULL)
        return;
    tmp = curr = *H_list;
    
    while (tmp != NULL)
    {
        curr = curr->next;
        free(tmp->Key);
        free(tmp->Value);
        tmp->next = NULL;
        tmp->prev = NULL;
        free(tmp);
        tmp = curr;
    }
    *H_list = NULL;
    return;
}


// use just while no find algo
char* FindByKey(t_data *H_list, char *Key)
{
    while(H_list != NULL)
    {
    
        if (ft_strncmp(Key , (char *)H_list->Key , ft_strlen(Key)) == 0)
            return (char *)H_list->Value;
        // if (Key == (char *)H_list->Key)
        H_list = H_list->next;
    }
    return NULL;
}

bool IsDuplicated(t_data *H_list, char *Key)
{
    while(H_list != NULL)
    {
    
        if (ft_strncmp(Key , (char *)H_list->Key , ft_strlen(Key)) == 0)
            return true;
        H_list = H_list->next;
    }
    return false;
}

void Print_list(t_data *H_List)
{

    while (H_List != NULL)
    {
        printf("Key : %s | Value : %s \n", (char *)H_List->Key , (char *)H_List->Value);
        H_List = H_List->next;
    }
    return ;
}