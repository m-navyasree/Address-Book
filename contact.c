#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include "colors.h"

//Print a horizontal line for table separation
void line(){
    printf("%s------------------------------------------------------------------------------------------------%s\n",INDIGO,RESET);
}

//sort contacts based on chosen field - name,phone and email
void sortContacts(AddressBook *addressBook, int sortCriteria) {
    Contact temp;
    int i, j;
    int count = addressBook->contactCount;
    //Bubble sort algorithm
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - 1 - i; j++) {
            int cmp = 0;
            if (sortCriteria == 1) { // compares Name
                cmp = strcasecmp(addressBook->contacts[j].name, addressBook->contacts[j + 1].name);
            } 
            else if (sortCriteria == 2) { // compares Phone
                cmp = strcmp(addressBook->contacts[j].phone, addressBook->contacts[j + 1].phone);
            } 
            else if (sortCriteria == 3) { // compares Email
                cmp = strcmp(addressBook->contacts[j].email, addressBook->contacts[j + 1].email);
            }
            if (cmp > 0) { //swap if out of order
                temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j + 1];
                addressBook->contacts[j + 1] = temp;
            }
        }
    }
}

//Validate such that name contains only letters,spaces, or dots
int validateName(const char *name) {
    int i = 0;
    for (; name[i] != '\0'; i++) {
        if ((isalpha(name[i])) || name[i] == ' ' || name[i] == '.') {
            continue;
        } else {
            return 0; 
        }
    }
    return 1; //valid
}
//Validate phone number - 10 digits and unique
int validatePhone(const char *phone, AddressBook *addressBook,int skip_i) {
    int j = 0;
    int l = strlen(phone);
    for (; phone[j] != '\0'; j++) {
        if (l != 10 || (!isdigit(phone[j]))) {
            return 0;
        }
    }
    //check uniqueness
    for (int i = 0; i < addressBook->contactCount; i++) {
        if(i==skip_i) continue;
        if (strcmp(addressBook->contacts[i].phone, phone) == 0) {
            return -1; // duplicate
        }
    }
    return 1; //valid
}
//Validate email format and uniqueness
int validateEmail(const char *mail,AddressBook *addressBook,int skip_i) {
    int p1 = -1, p2 = -1, c1 = 0, c2 = 0, k = 0;
    if (!(isalpha(mail[0]))) {  //1st char must be a letter
        return 0; 
    } else {
        for (; mail[k] != '\0'; k++) {
            if (mail[k] == '@') {
                p1 = k;
                c1++;
            }
            if (mail[k] == '.') {
                p2 = k;
                c2++;
            }
            //allow only letters,digits, '@' , and '.'
            if (!(isdigit(mail[k])) && !(mail[k] >= 'a' && mail[k] <= 'z') && mail[k] != '@' && mail[k] != '.') {
                return 0; 
            }
            if (c1 > 1 || c2 > 1) { //only one '@' and one '.'
                return 0; 
            }
        }
        //Basic format check: at pos > 2 and dot after '@' by atleast 3 characters
        if (!(p1 > 2 && (p2 - p1) > 3)) {
            return 0; 
        }
    }
    //check uniqueness
    for (int i = 0; i < addressBook->contactCount; i++) {
        if(i==skip_i) continue;
        if (strcmp(addressBook->contacts[i].email, mail) == 0) {
            return -1; // duplicate
        }
    }
    return 1; 
}

//Show all contacts with sorting
void listContacts(AddressBook *addressBook) 
{
    // Sort contacts based on the chosen criteria
    int x,sortCriteria;
    do{
        x=0;
        printf("%sEnter field to sort:%s %s1.Name %s2.Phone %s3.Email%s\n",ORANGE,RESET,GREEN,RESET,VIOLET,RESET);
        scanf("%d", &sortCriteria);
        getchar();
        if(sortCriteria > 3 || sortCriteria < 1){
            printf("%sInvalid Field!!%s\n",RED,RESET);
            x=1;
        }
    }while(x);
    sortContacts(addressBook, sortCriteria); //sort contacts
    line();
    printf("%s%-5s %-25s %-15s %-30s%s\n",BOLD,"S.No","Name","Phone","Email",RESET);line();
    //Display each content
    for (int i = 0; i < addressBook->contactCount; i++) {
        printf("%-5d %-25s %-15s %-30s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    line();
}

//Initialize address book and load contacts from file
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

//Save contacts and exit program
void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

//Create a new contact
void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    char name[20],phone[20],mail[50];
    while (1) { //Input name and Validate 
        printf("%sEnter name ➜  %s",BLUE,RESET);
        scanf(" %[^\n]", name); getchar();
        if (validateName(name)) break;
        printf("%sInvalid name!!%s\n",RED,RESET);
    }
    while (1) { //Input phone and Validate 
        printf("%sEnter phone number ➜  %s",CYAN,RESET);
        scanf(" %[^\n]", phone); getchar();
        int val=validatePhone(phone,addressBook,-1);
        if(val==1) break;
        else if(val==-1) printf("%sPhone number already exists!%s\n",RED,RESET);
        else printf("%sInvalid number!!%s\n",RED,RESET);
    }
    while (1) { //Input email and Validate 
        printf("%sEnter E-mail ID ➜  %s",ORANGE,RESET);
        scanf(" %[^\n]", mail); getchar();
        int val=validateEmail(mail,addressBook,-1);
        if(val==1) break;
        else if(val==-1) printf("%sEmail already exists!%s\n",RED,RESET);
        else printf("%sInvalid email!!%s\n",RED,RESET);
    }
    //Add contact if there is space
    if(addressBook->contactCount < 100){
        strcpy(addressBook->contacts[addressBook->contactCount].name,name);
        strcpy(addressBook->contacts[addressBook->contactCount].phone,phone);
        strcpy(addressBook->contacts[addressBook->contactCount].email,mail);
        addressBook->contactCount++;
        printf("%s✔ Contact added successfully!%s\n",GREEN,RESET);
    }else{
        printf("%sAddress book is full!%s\n",RED,RESET);
    }
}

//Search for contacts by name, phone, or email
int searchContact(AddressBook *addressBook,int found[]) 
{
    /* Define the logic for search */
    int x,opt,j,i,foundCount=0;
    char name[20],phone[20],mail[50];
    do{
        x=0;
        printf("%sEnter option to Search by ➜%s  %s1.Name\t%s2.Contact\t%s3.Email%s\t",PINK,RESET,BLUE,CYAN,ORANGE,RESET);
        scanf("%d",&opt);getchar();
        if(opt>3 || opt<1){
            printf("%sInvalid Option!!%s\n",RED,RESET);
            x=1;
        }
    }while(x);
    
    //Loop through contacts and store matching indexes in found[]
    switch(opt){
        case 1:
            printf("Enter name ➜  ");
            scanf(" %[^\n]",name);getchar();
            for(j=0;j<addressBook->contactCount;j++){
                if(strcmp(name,addressBook->contacts[j].name)==0){
                    found[foundCount++]=j;
                }
            }
            break;
        case 2:
            printf("Enter phone ➜  ");
            scanf(" %[^\n]",phone);getchar();
            for(j = 0; j < addressBook->contactCount; j++){
                if(strcmp(phone, addressBook->contacts[j].phone) == 0){
                    found[foundCount++]=j;
                }
            }
            break;
        case 3:
            printf("Enter email ➜  ");
            scanf(" %[^\n]",mail);getchar();
            for (j = 0; j < addressBook->contactCount; j++) {
            if (strcmp(mail, addressBook->contacts[j].email) == 0) {
                found[foundCount++]=j;
            }
        }
        break;
        default:
            printf("%sInvalid option!%s\n",RED,RESET);break;
    }
    //Display results
    if(!foundCount){
        printf("%sNo contacts found!%s\n",RED,RESET);
    }else{
        line();
        printf("%s%-10s %-27s %-27s %-27s%s\n",BOLD,"S.No","Name","Phone","Email",RESET);line();
        for(i=0;i<foundCount;i++){
            int k=found[i];
            printf("%-10d %-27s %-27s %-27s\n",i+1,addressBook->contacts[k].name,addressBook->contacts[k].phone,addressBook->contacts[k].email);
        }
        line();
        printf("%sTotal matches: %d%s\n",VIOLET,foundCount,RESET);
    }
    return foundCount;
}

//Edit an existing contact
void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    int opt,found[100],choice;
    char name[20],phone[20],mail[50];
    int count=searchContact(addressBook, found);  //Search for contact to edit
    if(count==0){
        return;
    }
    printf("%sSelect which contacts to edit from 1 - %d : %s",ORANGE,count,RESET);
    scanf("%d",&choice);getchar();
    if(choice<1 || choice > count){
        printf("%sInvalid choice!%s\n",RED,RESET);
        return;
    }
    int idx=found[choice-1];
    printf("%sSelect field to Edit ➜%s  %s1.Name\t %s2.Phone\t %s3.Email\t%s",PINK,RESET,BLUE,CYAN,ORANGE,RESET);
    scanf("%d",&opt);getchar();
    switch(opt){
        case 1: //Edit name
            do {
                printf("Enter NEW name ➜ ");
                scanf(" %[^\n]", name); getchar();
                if (!validateName(name)) {
                    printf("Invalid name! Only letters, spaces, and '.' allowed.\n");
                }
            } while (!validateName(name));
            strcpy(addressBook->contacts[idx].name, name);
            break;
        case 2: //Edit phone
            do {
                printf("Enter NEW phone ➜ ");
                scanf(" %[^\n]", phone); getchar();
                int val=validatePhone(phone,addressBook,idx);
                if(val==1) break;
                else if(val==-1) printf("%sPhone number already exists!%s\n",RED,RESET);
                else printf("%sInvalid phone!%s\n",RED,RESET);
            } while (1);
            strcpy(addressBook->contacts[idx].phone, phone);
            break;
        case 3: //Edit email
            do {
                printf("Enter NEW email ➜ ");
                scanf(" %[^\n]", mail); getchar();
                int val=validateEmail(mail,addressBook,idx);
                if(val==1) break;
                else if(val==-1) printf("%sEmail already exists!%s\n",RED,RESET);
                else printf("%sInvalid email format!%s\n",RED,RESET);
            } while (1);
            strcpy(addressBook->contacts[idx].email, mail);
            break;
        default:
            printf("%sInvalid field option!%s\n",RED,RESET);
            return;
    }
    printf("%s✔ Contact updated successfully!%s\n",GREEN,RESET);
}

//Delete a contact from the address book
void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    int found[100];
    int foundCount=searchContact(addressBook, found);
    int i,choice;
    if(foundCount==0){
        return;
    }
    //Select which contact to delete
    printf("%sEnter index from 1-%d to delete: %s",RED,foundCount,RESET);
    scanf("%d",&choice);getchar();
    if(choice<1||choice>foundCount){
        printf("%sInvalid choice!%s\n",RED,RESET);
        return;
    }
    int dlt_i=found[choice-1];
    //Shift all contacts after deleted one to fill the gap
    for(i=dlt_i;i<addressBook->contactCount-1;i++){
        addressBook->contacts[i]=addressBook->contacts[i+1];
    }
    addressBook->contactCount--; //Decrement total count
    printf("%s✔ Contact deleted%s\n",GREEN,RESET);
}
