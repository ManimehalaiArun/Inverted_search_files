#include "inverted_Search.h"

//display 
void display_database( Wlist *head[])
{
   printf("------------------------------------------------------------------------------------------------------------------------------------------\n");    
   printf("[index]\t\t[word]\t\t\t[File_count]\t\t[File_name and word_count]\n");
   printf("------------------------------------------------------------------------------------------------------------------------------------------\n");

    for(int i = 0; i < 27 ; i++)
    {
       
        if(head[i] != NULL)
        {
            print_word_count(head[i]);
        }
       
    }
  
}

int print_word_count(Wlist *head)
{
    
    //traverse through the Wlist 
    while(head != NULL)
    {
     int index = tolower(head->word[0]) % 97;

        // Handle non-alphabetic characters
        if (!(index >= 0 && index <= 25))
            index = 26;
    
        printf("[%d]\t\t[%s]\t\t\t%d file/s" ,index, head->word , head->file_count);
       
        Ltable *Thead = head->Tlink;

        //traverse through the Ltable 

        while(Thead)
        {
            printf("\t\tFile: %s -> %d" , Thead->file_name , Thead->word_count);
            Thead = Thead->table_link;
        }
        printf("\n");
        head = head->link;
    }
    return 0;
} 