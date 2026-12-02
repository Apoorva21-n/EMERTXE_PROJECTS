#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
    // Open contacts.csv file in write mode
      FILE *fp=fopen("contacts.csv","w");
    //check whether file is present
    if(fp==NULL)
    {
        printf("File not present\n");
        return ;
    }

    //total number of contacts in a file
    fprintf(fp,"%d\n",addressBook->contactCount);

    //If no contacts close file
    if(addressBook->contactCount==0)
    {
        fclose(fp);
        return ;
    }

    //write each contacts name phone email into the file
    for(int i=0;i<addressBook->contactCount;i++)
    {
    fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    
    }
    fclose(fp);
}

void loadContactsFromFile(AddressBook *addressBook) {
// Open contacts.csv file in read mode
    FILE *fp=fopen("contacts.csv","r");

    //check whether file is present
    if(fp==NULL)
    {
        printf("File not present\n");
        return ;
    }
    
     //total number of contacts in a file
    fscanf(fp,"%d",&addressBook->contactCount);

    //If no contacts close file
    if(addressBook->contactCount==0)
    {
        fclose(fp);
        return ;
    }

    //read each contacts name phone email from the file
    for(int i=0;i<addressBook->contactCount;i++)
    {
    fscanf(fp," %[^,],%[^,],%[^\n]",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    
    }
    fclose(fp);

}

