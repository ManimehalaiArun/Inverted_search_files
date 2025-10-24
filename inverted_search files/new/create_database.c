#include"inverted_Search.h"
char *fname;
void create_database(Flist *f_head, Wlist *head[])
{
    //traversing through file linked list 

    while(f_head)
    {
        read_datafile(f_head , head , f_head->file_name);
        f_head = f_head->link;
    }
   
}
//fun() is to read content of file and create Wlist

Wlist * read_datafile(Flist *file, Wlist *head[],char *filename)
{
    
    fname = filename;
    //open file in read mode
    FILE *fptr = fopen(filename , "r");

    if (!fptr)
    {
        printf("ERROR!!! opening file: %s\n", filename);
        return NULL;
    }
    //declare an array to store the word 

    char word[WORD_SIZE];
    
    while(fscanf(fptr , "%s" , word) != EOF )
    {
     for( int i = 0;word[i];i++ )
     word[i] = tolower(word[i]);
         // find index
       int  index = tolower(word[0]) % 97;
        int flag = 1;
      
     //other than the alphabet 
      if(!(index >= 0 &&  index <= 25))
     
       {
         index = 26;
       }
        
        if(head[index] != NULL)
        {
            Wlist *temp = head[index]; //hi 

            //compare new word with each node words 
            while(temp)
            {
                if(!strcmp(temp->word , word)) //hi compared 
                {
                    update_word_count(&temp, fname); //not found inserted 
                    flag = 0;
                    break;
                }
                temp = temp->link;
            }
        }
        if(flag == 1)
        {
            // if words are not repeated or head is empty 
            insert_at_last( &head[index] , word);
            
        }
        
    }
    fclose(fptr);
   
}

int update_word_count(Wlist *head[],char * file_name)
{
    //......3.TODo.......
    // check filenames are same or not 
    Ltable *temp = (*head)->Tlink;

    while (temp)
    {
        if(strcmp(temp->file_name,fname)==0) //filename compared ..whther word in same file repeated 
        {
            // if filenames are same => increment word_count
            temp->word_count = temp->word_count + 1;
            return 0;
        }
        temp = temp ->table_link;
    }

    // if filenames are different => increment file_count , create new Ltable node 
     Ltable *new_file = malloc(sizeof(Ltable));
        if (!new_file) //create new node--> when different file found to update word count,file name
        {
            printf("Memory allocation failed\n");
            return FAILURE;
        }

        //  new node->3fields of Ltable updated
          strcpy(new_file->file_name, file_name); //update new file name
          new_file->word_count = 1; // new word initiallly 1
          new_file->table_link = (*head)->Tlink; //link establihed head found by indexing bfr in alphabets
         
          (*head)->Tlink = new_file;//link b/w wlist and Ltable done

          (*head)->file_count = (*head)->file_count + 1 ;
    return 0;
}


