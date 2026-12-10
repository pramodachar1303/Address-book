/*
 * Project: Address Book Management System
 *
 * Objective:
 *   A menu-driven command-line application in C for storing, managing, and
 *   persisting contact records (Name, Phone Number, and Email) using
 *   structures, input validation, and CSV file handling.
 *
 * How It Works:
 *   1. On startup, main() initializes an AddressBook struct (capacity: 100
 *      contacts) and loads previously saved records from "database.csv" via
 *      load_contacts_from_file().
 *   2. It runs an interactive do-while menu loop offering 6 operations:
 *        - Add Contact   : Validates phone (10 digits, starts with 6-9, unique)
 *                          and email (lowercase, single '@', ends with ".com",
 *                          unique) before adding to memory.
 *        - Search Contact: Looks up contacts by Name (supports selecting from
 *                          multiple matches), Phone Number, or Email.
 *        - Edit Contact  : Searches for a contact and updates its Name, Phone,
 *                          or Email.
 *        - Delete Contact: Searches for a contact, asks for (y/n) confirmation,
 *                          and removes it from the list.
 *        - List Contacts : Prints all stored contacts in a formatted table.
 *        - Exit          : Writes all contacts back to "database.csv" via
 *                          save_contacts_to_file() and exits the program.
 */

#include "addressbook.h"


int main() 
{
    int choice;

    struct AddressBook addressBook;
    addressBook.contactCount = 0;
    addressBook.ir_size = 0;

	
	load_contacts_from_file(&addressBook);
    do 
    {
	printf("\n" CYAN "=== Address Book Menu ===" RESET "\n");
	printf("1. Add/Create contact\n");
	printf("2. Search contact\n");
	printf("3. Edit contact\n");
	printf("4. Delete contact\n");
	printf("5. List all contacts\n");
	printf("6. Exit\n");
	printf("Enter your choice: ");

	scanf("%d", &choice);

	switch (choice) 
	{
	    case 1:
		add_contact(&addressBook);
		break;
	    case 2:
		search_contact(&addressBook);
		break;
	    case 3:
		edit_contact(&addressBook);
		break;
	    case 4:
		delete_contact(&addressBook);
		break;
	    case 5:
		list_contacts(&addressBook);
		break;
	    case 6:
		save_contacts_to_file(&addressBook);
		printf(GREEN "Saving and Exiting...\n" RESET);
		break;
	    default:
		printf(RED "Invalid choice. Please try again.\n" RESET);
	}
    } while (choice != 6);

    return 0;
}

