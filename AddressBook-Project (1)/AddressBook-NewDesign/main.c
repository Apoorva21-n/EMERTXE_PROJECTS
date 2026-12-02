#include <stdio.h>
#include "contact.h"

int main() 
{
    int choice;
    AddressBook addressBook;
    // Initialize the address book
    initialize(&addressBook); 

    do 
    {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
    	printf("6. Save and Exit\n");		
        // printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) 
        {
            case 1:
            //Create address book
                createContact(&addressBook);
                break;
            case 2:
            //Search contact
                searchContact(&addressBook);
                break;
            case 3:
            // Edit contact to modify the contacts
                editContact(&addressBook);
                break;
            case 4:
            //To delete a contact
                deleteContact(&addressBook);
                break;
            case 5: 
            //To list the contacts         
                    int sortcriteria;
                    printf("enter choice to list contacts: ");
                    scanf("%d",&sortcriteria);
                listContacts(&addressBook,sortcriteria);
                break;
            case 6:
            //To save and exit
                printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
    
    return 0;
}
