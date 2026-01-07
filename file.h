#ifndef FILE_H
#define FILE_H

#include "contact.h" //Include AddressBook and Contact structures

//File fuction prototypes
void saveContactsToFile(AddressBook *addressBook);
void loadContactsFromFile(AddressBook *addressBook);

#endif
