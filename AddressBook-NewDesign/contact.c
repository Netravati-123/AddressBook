#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include<ctype.h>
//#include "populate.h"

void listContacts(AddressBook *addressBook) 
{
    // Sort contacts based on the chosen criteria
    int i, j;
    Contact temp;

    if(addressBook->contactCount == 0)
    {
        printf("No contacts available.\n");
        return;
    }

    /* Bubble sort contacts by name */
    for(i = 0; i < addressBook->contactCount - 1; i++)
    {
        for(j = 0; j < addressBook->contactCount - i - 1; j++)
        {
            if(strcmp(addressBook->contacts[j].name,
                      addressBook->contacts[j + 1].name) > 0)
            {
                temp = addressBook->contacts[j];

                addressBook->contacts[j] =
                    addressBook->contacts[j + 1];

                addressBook->contacts[j + 1] = temp;
            }
        }
    }

    /* Display contacts */
    printf("\n----- Contact List -----\n");

    for(i = 0; i < addressBook->contactCount; i++)
    {
        printf("\nContact %d\n", i + 1);
        printf("Name  : %s\n", addressBook->contacts[i].name);
        printf("Phone : %s\n", addressBook->contacts[i].phone);
        printf("Email : %s\n", addressBook->contacts[i].email);
    }
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */

    char name[50];
    char phone[20];
    char email[50];

    int i;
    int valid;


    /* Check address book is full */
    if(addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("Address Book is full!\n");
        return;
    }


    /* ================= NAME VALIDATION ================= */

    while(1)
    {
        valid = 1;

        printf("Enter name: ");
        scanf(" %[^\n]", name);

        if(strlen(name) == 0)
        {
            valid = 0;
        }

        for(i = 0; name[i] != '\0'; i++)
        {
            if(!isalpha(name[i]) && name[i] != ' ')
            {
                valid = 0;
                break;
            }
        }

        if(valid)
        {
            break;
        }

        printf("Invalid name! Use only alphabets and spaces.\n");
    }


    /* ================= PHONE VALIDATION ================= */

    while(1)
    {
        valid = 1;

        printf("Enter phone: ");
        scanf(" %[^\n]", phone);

        if(strlen(phone) != 10)
        {
            valid = 0;
        }

        for(i = 0; phone[i] != '\0'; i++)
        {
            if(!isdigit(phone[i]))
            {
                valid = 0;
                break;
            }
        }

        if(valid)
        {
            break;
        }

        printf("Invalid phone! Enter exactly 10 digits.\n");
    }


    /* ================= EMAIL VALIDATION ================= */

    while(1)
    {
        int at = 0;
        int at_pos = -1;
        int dot_pos = -1;

        valid = 1;

        printf("Enter email: ");
        scanf(" %[^\n]", email);

        /* Check spaces and uppercase */
        for(i = 0; email[i] != '\0'; i++)
        {
            if(email[i] == ' ')
            {
                valid = 0;
            }

            if(isupper(email[i]))
            {
                valid = 0;
            }

            if(email[i] == '@')
            {
                at++;
                at_pos = i;
            }
        }

        /* Must contain exactly one @ */
        if(at != 1)
        {
            valid = 0;
        }

        /* @ should not be first */
        if(at_pos == 0)
        {
            valid = 0;
        }

        /* Find .com */
        char *com = strstr(email, ".com");

        if(com == NULL)
        {
            valid = 0;
        }
        else
        {
            dot_pos = com - email;

            /* .com must be at the end */
            if(strcmp(com, ".com") != 0)
            {
                valid = 0;
            }

            /* At least one character between @ and .com */
            if(dot_pos <= at_pos + 1)
            {
                valid = 0;
            }

            /* @ and . cannot be adjacent */
            if(dot_pos == at_pos + 1)
            {
                valid = 0;
            }
        }

        if(valid)
        {
            break;
        }

        printf("Invalid email! Enter a valid email.\n");
    }


    /* ================= STORE CONTACT ================= */

    strcpy(addressBook->contacts[addressBook->contactCount].name, name);

    strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);

    strcpy(addressBook->contacts[addressBook->contactCount].email, email);

    addressBook->contactCount++;

    printf("Contact created successfully!\n");
}
    

void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */

    int choice;
    int i;
    int found = 0;
    int valid;

    char name[50];
    char phone[20];
    char email[50];

    if(addressBook->contactCount == 0)
    {
        printf("No contacts available.\n");
        return;
    }

    printf("\nSearch Contact By:\n");
    printf("1. Name\n");
    printf("2. Phone Number\n");
    printf("3. Email ID\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);

    /* ================= SEARCH BY NAME ================= */

    if(choice == 1)
    {
        while(1)
        {
            valid = 1;

            printf("Enter name: ");
            scanf(" %[^\n]", name);

            if(strlen(name) == 0)
            {
                valid = 0;
            }

            for(i = 0; name[i] != '\0'; i++)
            {
                if(!isalpha(name[i]) && name[i] != ' ')
                {
                    valid = 0;
                    break;
                }
            }

            if(valid)
                break;

            printf("Invalid name! Use only alphabets and spaces.\n");
        }

        for(i = 0; i < addressBook->contactCount; i++)
        {
            if(strcmp(addressBook->contacts[i].name, name) == 0)
            {
                printf("\nContact Found!\n");
                printf("Name  : %s\n", addressBook->contacts[i].name);
                printf("Phone : %s\n", addressBook->contacts[i].phone);
                printf("Email : %s\n", addressBook->contacts[i].email);

                found = 1;
            }
        }
    }

    /* ================= SEARCH BY PHONE ================= */

    else if(choice == 2)
    {
        while(1)
        {
            valid = 1;

            printf("Enter phone number: ");
            scanf(" %[^\n]", phone);

            if(strlen(phone) != 10)
            {
                valid = 0;
            }

            for(i = 0; phone[i] != '\0'; i++)
            {
                if(!isdigit(phone[i]))
                {
                    valid = 0;
                    break;
                }
            }

            if(valid)
                break;

            printf("Invalid phone! Enter exactly 10 digits.\n");
        }

        for(i = 0; i < addressBook->contactCount; i++)
        {
            if(strcmp(addressBook->contacts[i].phone, phone) == 0)
            {
                printf("\nContact Found!\n");
                printf("Name  : %s\n", addressBook->contacts[i].name);
                printf("Phone : %s\n", addressBook->contacts[i].phone);
                printf("Email : %s\n", addressBook->contacts[i].email);

                found = 1;
                break;
            }
        }
    }

    /* ================= SEARCH BY EMAIL ================= */

    else if(choice == 3)
    {
        while(1)
        {
            int at = 0;
            int at_pos = -1;
            int dot_pos = -1;

            valid = 1;

            printf("Enter email: ");
            scanf(" %[^\n]", email);

            for(i = 0; email[i] != '\0'; i++)
            {
                if(email[i] == ' ')
                    valid = 0;

                if(isupper(email[i]))
                    valid = 0;

                if(email[i] == '@')
                {
                    at++;
                    at_pos = i;
                }
            }

            /* Exactly one @ */
            if(at != 1)
                valid = 0;

            /* @ should not be first */
            if(at_pos == 0)
                valid = 0;

            /* Check .com */
            char *com = strstr(email, ".com");

            if(com == NULL)
            {
                valid = 0;
            }
            else
            {
                dot_pos = com - email;

                /* Must end with .com */
                if(strcmp(com, ".com") != 0)
                    valid = 0;

                /* Character must exist between @ and .com */
                if(dot_pos <= at_pos + 1)
                    valid = 0;
            }

            if(valid)
                break;

            printf("Invalid email! Enter a valid email.\n");
        }

        for(i = 0; i < addressBook->contactCount; i++)
        {
            if(strcmp(addressBook->contacts[i].email, email) == 0)
            {
                printf("\nContact Found!\n");
                printf("Name  : %s\n", addressBook->contacts[i].name);
                printf("Phone : %s\n", addressBook->contacts[i].phone);
                printf("Email : %s\n", addressBook->contacts[i].email);

                found = 1;
                break;
            }
        }
    }

    else
    {
        printf("Invalid choice! Enter 1, 2 or 3.\n");
        return;
    }

    if(found == 0)
    {
        printf("\nContact not found.\n");
    }
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */

    char search[50];
    char newName[50];
    char newPhone[20];
    char newEmail[50];

    int found[100];
    int count = 0;

    int choice;
    int selected;
    int index;
    int field;
    int i;

    if(addressBook->contactCount == 0)
    {
        printf("No contacts available.\n");
        return;
    }

    /* Search by */
    printf("\nEdit contact by:\n");
    printf("1. Name\n");
    printf("2. Phone Number\n");
    printf("3. Email ID\n");

    printf("Enter choice: ");
    scanf("%d", &choice);

    if(choice < 1 || choice > 3)
    {
        printf("Invalid choice.\n");
        return;
    }

    printf("Enter character/name/number to search: ");
    scanf(" %[^\n]", search);

    /* Find matching contacts */
    for(i = 0; i < addressBook->contactCount; i++)
    {
        if(choice == 1)
        {
            if(strstr(addressBook->contacts[i].name, search) != NULL)
            {
                found[count] = i;
                count++;
            }
        }
        else if(choice == 2)
        {
            if(strstr(addressBook->contacts[i].phone, search) != NULL)
            {
                found[count] = i;
                count++;
            }
        }
        else if(choice == 3)
        {
            if(strstr(addressBook->contacts[i].email, search) != NULL)
            {
                found[count] = i;
                count++;
            }
        }
    }

    /* No matching contact */
    if(count == 0)
    {
        printf("Contact not found.\n");
        return;
    }

    /* Display matching contacts */
    printf("\nMatching contacts:\n");

    for(i = 0; i < count; i++)
    {
        index = found[i];

        printf("\n%d.\n", i + 1);
        printf("Name  : %s\n",
               addressBook->contacts[index].name);

        printf("Phone : %s\n",
               addressBook->contacts[index].phone);

        printf("Email : %s\n",
               addressBook->contacts[index].email);
    }

    /* Select contact */
    printf("\nEnter contact number to edit: ");
    scanf("%d", &selected);

    if(selected < 1 || selected > count)
    {
        printf("Invalid contact number.\n");
        return;
    }

    index = found[selected - 1];

    /* Display selected contact */
    printf("\nSelected contact:\n");
    printf("Name  : %s\n", addressBook->contacts[index].name);
    printf("Phone : %s\n", addressBook->contacts[index].phone);
    printf("Email : %s\n", addressBook->contacts[index].email);

    /* Choose what to edit */
    printf("\nWhat do you want to edit?\n");
    printf("1. Name\n");
    printf("2. Phone Number\n");
    printf("3. Email ID\n");

    printf("Enter choice: ");
    scanf("%d", &field);

    if(field == 1)
    {
        printf("Enter new name: ");
        scanf(" %[^\n]", newName);

        strcpy(addressBook->contacts[index].name, newName);
    }
    else if(field == 2)
    {
        printf("Enter new phone number: ");
        scanf(" %[^\n]", newPhone);

        strcpy(addressBook->contacts[index].phone, newPhone);
    }
    else if(field == 3)
    {
        printf("Enter new email: ");
        scanf(" %[^\n]", newEmail);

        strcpy(addressBook->contacts[index].email, newEmail);
    }
    else
    {
        printf("Invalid choice.\n");
        return;
    }

    printf("\nContact edited successfully.\n");
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    char search[50];
    int found[100];
    int count = 0;
    int i, choice, index, j;

    if(addressBook->contactCount == 0)
    {
        printf("No contacts available.\n");
        return;
    }

    printf("Enter character/name to search: ");
    scanf(" %[^\n]", search);

    /* Search matching names */
    for(i = 0; i < addressBook->contactCount; i++)
    {
        if(strstr(addressBook->contacts[i].name, search) != NULL)
        {
            found[count] = i;
            count++;
        }
    }

    /* No matching contact */
    if(count == 0)
    {
        printf("Contact not found.\n");
        return;
    }

    /* Display all matching contacts */
    printf("\nMatching contacts:\n");

    for(i = 0; i < count; i++)
    {
        index = found[i];

        printf("\n%d. %s\n", i + 1,
               addressBook->contacts[index].name);

        printf("Phone : %s\n",
               addressBook->contacts[index].phone);

        printf("Email : %s\n",
               addressBook->contacts[index].email);
    }

    /* Select contact */
    printf("\nEnter contact number to delete: ");
    scanf("%d", &choice);

    if(choice < 1 || choice > count)
    {
        printf("Invalid choice.\n");
        return;
    }

    /* Get actual array index */
    index = found[choice - 1];

    /* Delete by shifting */
    for(j = index; j < addressBook->contactCount - 1; j++)
    {
        addressBook->contacts[j] =
            addressBook->contacts[j + 1];
    }

    addressBook->contactCount--;

    printf("Contact deleted successfully.\n");
}