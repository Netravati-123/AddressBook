#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
    FILE *fptr=fopen("contact.csv","w");
    if(fptr==NULL)
    {
        printf("File cannot be opened\n");
        return;
    }
    int i;
    for(i=0;i<addressBook->contactCount;i++)
    {
        fprintf(fptr,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    fclose(fptr);
    printf("Contact saved successfully\n");
  
}

void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fptr;

    addressBook->contactCount = 0;

    fptr = fopen("contact.csv", "r");

    if(fptr == NULL)
    {
        printf("No saved contacts found.\n");
        return;
    }

    while(addressBook->contactCount < MAX_CONTACTS &&
          fscanf(fptr, " %49[^,],%19[^,],%49[^\n]",
                 addressBook->contacts[addressBook->contactCount].name,
                 addressBook->contacts[addressBook->contactCount].phone,
                 addressBook->contacts[addressBook->contactCount].email) == 3)
    {
        addressBook->contactCount++;
    }

    fclose(fptr);

    printf("%d contacts loaded.\n", addressBook->contactCount);
}