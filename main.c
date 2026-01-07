/*Name      : Mothukuru Navya Sree
Date        : 17-08-2025
Description : This application allows users to store, manage, and retrieve contact information for multiple people. 
                It provides a digital alternative to keeping contact details in a diary, making it easier to find and update contacts.*/
                
#include <stdio.h>
#include "contact.h"
#include "colors.h"

int main() {
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Start with an empty address book

    do {
        //Show menu options with colorful headers
        printf("%s\n======= Address Book Menu =======%s\n",INDIGO,RESET);
        printf("%s1. Create contact%s\n", GREEN, RESET);
        printf("%s2. Search contact%s\n", BLUE, RESET);
        printf("%s3. Edit contact%s\n", YELLOW, RESET);
        printf("%s4. Delete contact%s\n", RED, RESET);
        printf("%s5. List all contacts%s\n", CYAN, RESET);
        printf("%s6. Save contacts%s\n", VIOLET, RESET);
        printf("%s7. Exit%s\n", ORANGE, RESET);
        printf("%sEnter your choice:%s ",BOLD,RESET);
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                createContact(&addressBook); //Add a new contact
                break;
            case 2:{
                int found[100];
                searchContact(&addressBook,found); //Search for existing contact
                break;}
            case 3:
                editContact(&addressBook); //Modify contact details
                break;
            case 4:
                deleteContact(&addressBook); //Remove a contact
                break;
            case 5:         
                listContacts(&addressBook); //Display all contacts
                break;
            case 6:
                printf("%sSaving and Exiting...%s\n",VIOLET,RESET);
                saveContactsToFile(&addressBook);  //Save contacts to file
                break;
            case 7:
                printf("%sExiting the AddressBook%s\n",ORANGE,RESET); //Exit program
                return 0;
            default:
                printf("%sInvalid choice. Please try again.%s\n",RED,RESET); //Handle invalid input
        }
    } while (choice != 7);
    
    return 0;
}
