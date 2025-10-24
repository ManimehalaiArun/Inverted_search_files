#include "inverted_Search.h" 

int save_database( Wlist *head[])
{
    char file_name[FNAME_SIZE];

    printf("Enter the file name\n");
    scanf("%s" , file_name);

    //open file in write 

    FILE *fptr = fopen(file_name , "w"); 

    int i;

    for(i = 0; i < 27; i++)
    {
        if(head[i] != NULL)
        {
            write_databasefile(head[i] , fptr);
        }
    }
    printf("Database saved successfully\n");
    fclose(fptr);
    return SUCCESS;
}

void write_databasefile(Wlist *head, FILE *databasefile)
{
    //..........5.TODO.........
    // #[index] : [word] : [file_count] : file_name : [word_count];
    while(head != NULL)
    {
        int index = tolower(head->word[0]) % 97;

        // Handle non-alphabetic characters
        if (!(index >= 0 && index <= 25))
            index = 26;
         fprintf(databasefile,"#[%d] word is [%s]: file_count: %d " ,index , head->word , head->file_count);

    //traverse Ltable Tlink 
   // Wlist *temp = head->Tlink;
    Ltable *temp = head->Tlink;
   while (temp != NULL)
    {
        
        fprintf(databasefile, ": %s : %d \n",temp->file_name,temp->word_count); 
        temp = temp->table_link;  
       
    }
    fprintf(databasefile, "\n");
   head = head ->link; //traverse nxt word of next node
}
}