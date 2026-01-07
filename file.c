#include <stdio.h>
#include <string.h>
#include "file.h"

//Save all contacts to "contacts.csv"
void saveContactsToFile(AddressBook *addressBook) {
    //open the file in write mode, this will overwrite the existing data
    FILE *fp=fopen("contacts.csv","w");
    if(fp==NULL){
        perror("ERROR: ");
        return;
    }
    fprintf(fp,"%d\n",addressBook->contactCount); //Save number of contacts
    //Loop through each contact and write details in CSV format
    for(int i=0;i<addressBook->contactCount;i++){
        fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    fclose(fp); //close the file to save changes
    printf("Contacts saved to contacts.csv\n");
}

//Load all contacts from "contacts.csv"
void loadContactsFromFile(AddressBook *addressBook) {
    FILE *fp=fopen("contacts.csv","r");
    if(fp==NULL){
        perror("ERROR: ");
        return;
    }
    fscanf(fp,"%d\n",&addressBook->contactCount); //Read number of contacts
    //Loop to read each contact's details
    for(int i=0;i<addressBook->contactCount;i++){
        fscanf(fp,"%[^,],%[^,],%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    fclose(fp); //Close file after reading
}
