#ifndef CONTACT_H
#define CONTACT_H

//Maximum number of contacts the address book can hold
#define MAX_CONTACTS 100

//Structure to store individual contact details
typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

//Structure to store the entire address book
typedef struct {
    Contact contacts[100];
    int contactCount;
} AddressBook;

//Function prototypes
void createContact(AddressBook *addressBook);
int searchContact(AddressBook *addressBook,int found[]);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *AddressBook);

#endif
