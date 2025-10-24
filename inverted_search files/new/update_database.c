#include "inverted_Search.h"

int update_database(Wlist *head[], Flist **f_head)
{
    // prompt the user for new file name

    char file_name[FNAME_SIZE];
    printf("Enter the file name\n");
    scanf("%s", file_name);

    // validation and add that to file linked list
    // copy and paste from file_validation file
    int empty = isFileEmpty(file_name);

    if (empty == FILE_NOTAVAILABLE)
    {
        printf("\nFile : %s is not available \n", file_name);
        printf("Hence we are not adding that file into file linked list\n");
        return FAILURE;
    }
    else if (empty == FILE_EMPTY)
    {
        printf("\nFile : %s is not having any content \n", file_name);
        printf("Hence we are not adding that file into file linked list\n");
        return FAILURE;
    }
    else
    {
        // add files to file LL
        int ret_val = to_create_list_of_files(f_head, file_name);

        if (ret_val == SUCCESS)
        {
            printf("\nSuccessfully inserted the file %s into file linked list\n", file_name);

           
        }
        else if (ret_val == REPEATATION)
        {
            printf("This file %s is repeated . Do not add that file to file linked list\n", file_name);
            return FAILURE;
        }
        else
        {
            printf("Failure\n");
            return FAILURE;
        }
         // create database only for newly added files
            Flist *temp = *f_head;
            while (temp != NULL)
            {
                if (!strcmp(temp->file_name, file_name))
                {
                    create_database(temp, head);
                    break;
                }
                temp = temp->link;
            } 
    }return SUCCESS; 

}