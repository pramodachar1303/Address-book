#ifndef CONTACT_H
#define CONTACT_H
#include<stdio.h>
#include<string.h>
#include<ctype.h>

// ANSI Color codes for terminal display
#define RESET   "\033[0m"
#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define BLUE    "\033[1;34m"
#define MAGENTA "\033[1;35m"
#define CYAN    "\033[1;36m"

struct Contact{
    char name[50];
    char phone[15];
    char email[50];
};

struct AddressBook {
    struct Contact contacts[100];
    int contactCount;
    int index_record[100];
    int ir_size;
};

void add_contact(struct AddressBook *addressBook);
void search_contact(struct AddressBook *addressBook);
void edit_contact(struct AddressBook *addressBook);
void delete_contact(struct AddressBook *addressBook);
void list_contacts(struct AddressBook *addressBook);
void save_contacts_to_file(struct AddressBook *addressBook);
void load_contacts_from_file(struct AddressBook *addressBook);
int is_number_exist(struct AddressBook *addressBook, char *temp_number);
int is_email_exist(struct AddressBook *addressBook, char *temp_email);

#endif
