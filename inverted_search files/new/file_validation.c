#include"inverted_Search.h"

void file_validation_n_file_list(Flist **f_head, char *argv[])
{
    int i = 1 , empty;
    while(argv[i] != NULL)
    {
        empty = isFileEmpty(argv[i]);
        if(empty == FILE_NOTAVAILABLE)
        {
            printf("File : %s is not available \n" , argv[i]);
            printf("Hence we are not adding that file into file linked list\n");
            i++;
            continue;
        }
        else if(empty == FILE_EMPTY)
        {
            printf("File : %s is not having any content \n" , argv[i]);
            printf("Hence we are not adding that file into file linked list\n");
            i++;
            continue;
        }
        else
        {
            int ret_val = to_create_list_of_files(f_head , argv[i]);

            if(ret_val == SUCCESS)
            {
                printf("FILE INSERTED SUCCESSFULLY -- %s -- INTO FILE LINKED LIST\n", argv[i]);
            }
            else if(ret_val == REPEATATION )
            {
                printf("This file %s is repeated . Do not add that file to file linked list\n" , argv[i]);
            }
            else
            {
                printf("Failure\n");
            }
            i++;
            continue;
        }
    }
}

//fun is to check file availability and for file contents
 
int isFileEmpty(char *filename)
{
    FILE *fptr = fopen(filename , "r");
    if(fptr == NULL)
    {
        if(errno == ENOENT)
        {
            return FILE_NOTAVAILABLE;
        }
    }
    fseek(fptr , 0 , SEEK_END);
    if(ftell(fptr) == 0)
    {
        return FILE_EMPTY;
    }
fclose(fptr);
return SUCCESS;
}

// fun() is to "create file " linked list (insert_last())

int to_create_list_of_files(Flist **f_head, char *name)
{    //create a new node
    Flist *new = malloc(sizeof(Flist));
    
    //validate the memory allocation
    if (new == NULL)
        {
            return FAILURE;  // memory allocation failed
        }

    // Initialize the new node
    strcpy(new->file_name, name);
    new->link = NULL;

    // If list is empty, insert as first node
    if (*f_head == NULL)
    {
        *f_head = new;
        return SUCCESS;
    }
    // Check the  file is already exists in the list 
    // travesrse  the list of files
      Flist *temp = *f_head;
    while (temp != NULL)
    {
        if (strcmp(temp->file_name, name) == 0) //similar file name
        {
            return REPEATATION;  // duplicate file found
        }
        temp = temp->link;
    }

    //insert at the last of the list
    temp = *f_head;
    while (temp->link != NULL)
        {
            temp = temp->link;
        }
    temp->link = new;

    return SUCCESS;
}

