#include "inverted_Search.h"

int main(int argc , char *argv[])
{
    system("clear");
    Wlist *head[27] = {NULL};
    int choice;
    char select;

    //validate CLA
    if(argc <= 1 )
    {
        printf("Enter the valid no. arg\n");
        printf("./Slist.exe file1.txt file2.txt ........\n");
        return 0;
    }

    //create the file linked list 
    //declare head pointer 
    Flist *f_head = NULL;

    //validation of CLA(availability , file content , duplicancy)
    file_validation_n_file_list(&f_head , argv);


    if(f_head == NULL)
    {
        printf("No files added to file linked list\n");
        printf("Hence process got terminated\n");
        return 1;
    }

    //........2.TODO ........
    //prompt the menu to user
   do
    {
        printf("\nMenu:\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search for a Word\n");
        printf("4. Save Database\n");
        printf("5. Update Database\n");
        printf("6. Exit\n");
        
        printf("Enter your choice: ");
        scanf("%d", &choice); 


    switch(choice)
    {

    case 1: 
            create_database(f_head , head);
            printf("\n---------------- DATABASE -> CREATED SUCCUSSEFULLY ------------\n");
            break;

    case 2: 
            display_database(head);
            break;
    case 3: 
            {
            char word[WORD_SIZE];
            printf("Enter the word to search : ");
            scanf("%s" , word);
            int index;
            
            search(head[tolower(word[0]) % 97 ], word);
            }
            break;
           
    case 4 : 
            save_database(head);
            printf("\n----------------- DATABASE -> SAVED SUCCESSFULLY ----------------\n");
            break;
    case 5 :
            update_database(head,&f_head);
            //printf("-------------------- UPDATED SUCCESSFULLY ------------------------------\n");

    case 6:
            printf("\n-------------------------- Exiting !!! -------------------------------\n");
            break;

    default:
        printf("INVALID CHOICE. TRY AGAIN !!!\n");
        }
        if (choice != 6)  
        {
            printf("\n");
            printf("Do you want to continue (y/n): ");
            scanf(" %c", &select); 
        }
        else
        {
            select = 'n'; 
        }

    } while (select == 'y' || select == 'Y'); 

    return 0;
}

