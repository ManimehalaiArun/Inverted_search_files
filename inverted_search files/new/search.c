#include"inverted_Search.h"

int search( Wlist *head, char *word)
{
    //check list is empty or not 
    if(head == NULL)
    {
       // printf("List is empty \n");
        printf("Search word not found\n");
        return 0;
    }

    //list is not empty 
    //traverse 
    while(head)
    {
        //compare each node word with search word

        if(!strcmp(head->word , word))
        {
            printf("Word %s is present in %d file/s\n" , word , head->file_count);

            Ltable *Thead = head->Tlink;

            while(Thead) //traverse through all Ltable
            {
                printf("\t\tIn file : %s  %d \n" , Thead->file_name, Thead->word_count);
                Thead = Thead->table_link;
            }
            printf("\n");
            return 0;       //search word found
        }
        head = head->link;
    }
    printf("Search word not found\n");
    return SUCCESS;
}


