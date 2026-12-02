#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook,int sortcriteria) 
{
    // Sort contacts based on the chosen criteria
    switch(sortcriteria)
    {
        case 1:
        printf("sorting by name\n");
        for(int i=0;i<addressBook->contactCount-1;i++)
        {
            for(int j=0;j<addressBook->contactCount-i-1;j++)
            {
                if(strcasecmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name)>0)
                {
                    Contact temp=addressBook->contacts[j];
                    addressBook->contacts[j]=addressBook->contacts[j+1];
                    addressBook->contacts[j+1]=temp;
                }
            }
        }
    //After sorting print all contacts 
    printf("%-5s %-10s %-10s %s\n", "Id", "Name", "Phone", "Email");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("%-5d %-10s %-10s %-25s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);

    }
    break;

    case 2:
    printf("sorting by phone\n");
    //sort by using phone number 
    for(int i=0;i<addressBook->contactCount-1;i++)
    {
        for(int j=0;j<addressBook->contactCount-i-1;j++)
        {
            if(strcmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone)>0)
            {
                Contact temp=addressBook->contacts[j];
                addressBook->contacts[j]=addressBook->contacts[j+1];
                addressBook->contacts[j+1]=temp;

            }

        }
    }
    //After sorting print all contacts 
    printf("%-5s %-10s %-10s %-25s\n", "Id", "Name", "Phone", "Email");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("%-5d %-10s %-10s %-25s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    break;

    case 3:
    printf("Sorting by email\n");
    //sorting by using email id 
    for(int i=0;i<addressBook->contactCount-1;i++)
        {
            for(int j=0;j<addressBook->contactCount-i-1;j++)
            {
                if(strcmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email)>0)
                {
                    Contact temp=addressBook->contacts[j];
                    addressBook->contacts[j]=addressBook->contacts[j+1];
                    addressBook->contacts[j+1]=temp;
                }
            }
        }
    ////After sorting print all contacts 
    printf("%-5s %-10s %-10s %-25s\n", "Id", "Name", "Phone", "Email");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("%-5d %-15s %-15s %-25s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    break;
    default:
    printf("exit");
    }
    
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
   // populateAddressBook(addressBook);
    
    // Load contacts from file during initialization 
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

//Check whether the entered name is valid 
int validatename(char *name)
{
    for(int i=0;name[i]!='\0';i++)
    {
        if(!((name[i]>='A' && name[i]<='Z') ||
        (name[i]>='a' && name[i]<='z') ||
        (name[i]==' ')))
        {
            return 0;
        }
    }
          return 1;
}
int validatephone(char *phone)
{
    //Check whether the entered phone number is valid 
    if(strlen(phone)!=10)
    {
        return 0;
    }
    for(int i=0;phone[i]!='\0';i++)
    {
        if(phone[i]<'0' || phone[i]>'9') 
        {
        return 0;
        }
        
    }
    return 1;
}
int validateemail(char *email)
{
    // int len=strlen(email);
    // if(len<=10)
    // {
    //     return 0;
    // }

    // char *domain=strstr(email,"@gmail.com");

    // if((domain!=NULL && strcmp(domain,"@gmail.com"))==0)
    // {
    //     return 1;
    // }
    // return 0;

    int at=0;
    int dot=0;
    // Count the number of '@' and '.' characters in the email
    for(int i=0;email[i]!='\0';i++)
    {
        if(email[i]=='@')
        at++;

        if(email[i]=='.')
        dot++;
    }

    // Validate the email format and check the position of '@' and '.'
    if(at!=1||dot==0)
    return 0;

    char *atpos=strchr(email,'@');
    if(atpos==email)
    return 0;

    if(atpos[1]=='\0')
    return 0;
    
    char *dotpos=strchr(email,'.');
    if(dotpos<atpos || dotpos[1]=='\0')
    return 0;

    return 1;

}

void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    int i=addressBook->contactCount;

        // create contact by adding name
        do
        {
        printf("Enter name : ");
        scanf(" %[^\n]",addressBook->contacts[i].name);

        // check whether the entered name is valid or invalid
        if(!validatename(addressBook->contacts[i].name))
        {
            printf("Invalid name\n");
        }
        }while(!validatename(addressBook->contacts[i].name));
    
        // create contact by adding phone number
        do{
            printf("Enter mobile no : ");
            scanf(" %[^\n]",addressBook->contacts[i].phone);

            // check whether the entered phonr number is valid or invalid
            if(!validatephone(addressBook->contacts[i].phone))
            {
                printf("Invalid number\n");
            }
            else
            {
                //If the number is valid check for duplicate
                int duplicate=0;
                for(int j=0;j<addressBook->contactCount;j++)
                {
                    if(strcmp(addressBook->contacts[i].phone,addressBook->contacts[j].phone)==0)
                    {
                        duplicate=1;
                        break;
                    }
                }
                //If duplicate is found break
                if(duplicate)
                {
                    printf("Mobile number already exists\n");
                }
                else
                {
                    break;
                }
            }
        }while(1);
    

        // create contact by adding email id
        do{
            printf("Enter email : ");
            scanf(" %[^\n]",addressBook->contacts[i].email);
            // check whether the entered email id is valid or invalid
            if(!validateemail(addressBook->contacts[i].email))
            {
                printf("Invalid email\n");
            }
            int duplicate = 0;
            //If the id is valid check for duplicate
            for (int j = 0; j < addressBook->contactCount; j++)
            {
                if (strcasecmp(addressBook->contacts[j].email,
                            addressBook->contacts[i].email) == 0)
                {
                    duplicate = 1;
                    printf("Email already exists. Enter a different email.\n");
                    break;
                }
            }
            //If duplicate is found break
            if (!duplicate)
                break;

} while(!validateemail(addressBook->contacts[i].email));

    //after adding the contacts increment the contact count value
    addressBook->contactCount++;
    printf("Contact created successfully\n");
}

int searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    int choice;
    //Search by using name or phone number or email id
    printf("choose to search by\n1. name\n2. mobileno\n3.emailid\n");
    scanf("%d",&choice);

    switch(choice)
    {
        case 1:
        {
        char name[100];
        printf("search by name\n");
        scanf(" %[^\n]",name);
        //Check the name is valid or not 
        if(!validatename(name))
        {
            printf("Invalid name");
            return -1;
        }
        int found=0;
        int count=0;
        int index[100];
        // Search through all contacts and store the indexes of matching names
         for(int i=0;i<addressBook->contactCount;i++)
         {
            if(strcasestr(addressBook->contacts[i].name,name)!=NULL)
            {
            // Check whether the entered name matches any contact name
               index[count]=i;
               count++;
                found=1;
            }
        }
        if(!found)
        {
            // Check if no matching contact was found
            printf("Contact not found\n");
            return -1;
        }
        printf("Contact found\n");
        // Display all the contacts that matched the search
        for(int i=0;i<count;i++)
        {
            int j=index[i];
            printf("%d. %s\t%s\t%s\n",i+1,addressBook->contacts[j].name,addressBook->contacts[j].phone,addressBook->contacts[j].email);
        }
        return -1;
        }

        case 2:
        {
        printf("search by phone\n");
        printf("Enter the mobile no: ");
        char phone[100];
        scanf(" %[^\n]",phone);
        //Check the phone number is valid or not 
        if(!validatephone(phone))
        {
            printf("Invalid number\n");
            return -1;
        }
        //If the phone number is valid then search for the contact
            for(int i=0;i<addressBook->contactCount;i++)
            {
                if(strcmp(addressBook->contacts[i].phone,phone)==0)
                {
                    //If phone number found then print the number
                    printf("%s\t%s\t%s\t",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                    return i;
                }
            }
            //if number not found print not found
            printf("Contact not found\n");
            return -1;
        }

        case 3:
        {
        printf("search by email\n");      
        printf("Enter the email id: ");
        char email[100];
        scanf(" %[^\n]",email);
        int ret=0;
        //Check the email id is valid or not 
        if(!validateemail(email))
        {
            printf("Invalid email\n");
            return -1;
        }
        //If the email id is valid then search for the contact
            for(int i=0;i<addressBook->contactCount;i++)
            {
                if(strcasecmp(addressBook->contacts[i].email,email)==0)
                {
                    //If email id found then print the number
                    printf("%s\t%s\t%s\t",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                   return i;
                }
            }
            //if email id not found print not found
            printf("Contact not found\n");
            return -1;
        }
                default:
        printf("Invalid choice\n");
    }
}

void editContact(AddressBook *addressBook)
{
    int searchChoice;
    char search[100];
    int index[100];
    int count = 0;
    printf("\nSearch contact using:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter your choice: ");
    scanf("%d", &searchChoice);
    // Validate the search option
    if(searchChoice<1 || searchChoice>3)
    {
        printf("Invalid choice\n");
        return;
    }

    printf("Enter contact to edit: ");
    scanf(" %[^\n]", search);
    // Search for contacts based on the selected search criteria
    for(int i=0;i<addressBook->contactCount;i++)
    {
        int match=0;

        if(searchChoice==1)
        {
            // Check whether the entered name matches the contact name
            if(strcasestr(addressBook->contacts[i].name,search)!=NULL)
            {
                match=1;
            }
        }
        else if(searchChoice==2)
        {
            // Check whether the entered phone number exactly matches
            if(strcmp(addressBook->contacts[i].phone,search)==0)
            {
                match=1;
            }
        }
        else if(searchChoice==3)
        {
            if(strcasestr(addressBook->contacts[i].email,search)!=NULL)
            {
                match=1;
            }
        }

        if(match)
        {
            // Store the index of the matching contact and display it
            index[count]=i;
            printf("%d. %s\t%s\t%s\n", count + 1, addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            count++;
        }
    }
    // If no contact matches the search, exit the function
    if(count==0)
    {
        printf("Contact not found\n");
        return;
    }

    int selectedindex;
    // If only one contact is found, select it directly
    if(count==1)
    {
        selectedindex=index[0];
    }
    else
    {
        int choice2;
        printf("Multiple contacts found\n");
        printf("Enter the contact number to select: ");
        scanf("%d",&choice2);
        // Validate the selected contact number
        if(choice2<1 || choice2>count)
        {
            printf("Invalid choice\n");
            return;
        }
        // Convert the user's choice into the actual array index
        selectedindex=index[choice2-1];
    }

    int choice;
    printf("\nWhat do you want to edit?\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch(choice)
    {
        case 1:
        {
            char name[100];
            printf("Enter new name: ");
            scanf(" %[^\n]", name);

            if(!validatename(name))
            {
                printf("Invalid name\n");
                return;
            }

            strcpy(addressBook->contacts[selectedindex].name, name);

            printf("Contact updated successfully\n");
            break;
        }

        case 2:
        {
            char phone[100];

            printf("Enter new mobile number: ");
            scanf(" %[^\n]", phone);

            if(!validatephone(phone))
            {
                printf("Invalid mobile no\n");
                return;
            }
            // Check whether the new phone number already belongs to another contact
            for(int i=0;i<addressBook->contactCount;i++)
            {
                if(i!=selectedindex &&
                   strcmp(addressBook->contacts[i].phone, phone) == 0)
                {
                    printf("Mobile number already exists\n");
                    return;
                }
            }

            strcpy(addressBook->contacts[selectedindex].phone, phone);

            printf("Contact updated successfully\n");
            break;
        }

        case 3:
        {
            char email[100];

            printf("Enter new email: ");
            scanf(" %[^\n]", email);

            if(!validateemail(email))
            {
                printf("Invalid email\n");
                return;
            }

            strcpy(addressBook->contacts[selectedindex].email,email);

            printf("Contact updated successfully\n");
            break;
        }

        default:
        {
            printf("Invalid choice\n");
            return;
        }
    }
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
 
 int searchChoice;
int found[100];
int count = 0;

printf("\nDelete Contact Using:\n");
printf("1. Name\n");
printf("2. Phone\n");
printf("3. Email\n");
printf("Enter your choice: ");
scanf("%d", &searchChoice);
// Validate the user's search option
if (searchChoice<1 || searchChoice>3)
{
    printf("Invalid choice\n");
    return;
}

char search[100];
// Take the search input based on the selected option
if (searchChoice==1)
{
    printf("Enter name: ");
    scanf(" %[^\n]", search);
}
else if (searchChoice==2)
{
    printf("Enter phone number: ");
    scanf(" %[^\n]", search);
}
else
{
    printf("Enter email: ");
    scanf(" %[^\n]", search);
}
// Search through all contacts and identify matching contacts
for (int i=0;i<addressBook->contactCount;i++)
{
    int match=0;

    if (searchChoice==1)
    {
        if (strcasestr(addressBook->contacts[i].name,search)!=NULL)
        {
            match=1;
        }
    }
    else if(searchChoice==2)
    {
        if (strcmp(addressBook->contacts[i].phone,search)==0)
        {
            match=1;
        }
    }
    else
    {
        if(strcasecmp(addressBook->contacts[i].email,search)==0)
        {
            match=1;
        }
    }

    if (match)
    {
        // Store the index of the matching contact and display it
        found[count]=i;
        printf("%d\t%s\t%s\t%s\n",count + 1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        count++;
    }
}

if(count==0)
{
    // If no matching contact is found, exit the function
    printf("Contact not found\n");
    return;
}
// Select the contact to delete
int index;
if(count==1)
{
    // If only one contact matches, select it directly
    index=found[0];
}
else
{
    int choice;

    printf("Which contact do you want to delete: ");
    scanf("%d", &choice);
    // Validate the user's selected contact number
    if (choice<1 || choice>count)
    {
        printf("Invalid choice\n");
        return;
    }
    // Get the actual array index of the selected contact
    index=found[choice-1];
}
// Shift all contacts after the deleted contact one position to the left
for (int i=index;i<addressBook->contactCount-1;i++)
{
    addressBook->contacts[i]=addressBook->contacts[i+1];
}
//Decrement the contactcount value
addressBook->contactCount--;
printf("Contact deleted successfully\n");
 

}
