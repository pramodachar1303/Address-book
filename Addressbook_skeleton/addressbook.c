#include "addressbook.h"
int is_all_digits(char *);
int check_char(char *,int *);
int is_number_exist(struct AddressBook *, char *);
int is_email_exist(struct AddressBook *, char *);
struct Contact *search(struct AddressBook *);

// Prompts user for name, phone, and email, validates them, and adds a new contact to the address book.
void add_contact(struct AddressBook *addressBook)
{
    char temp_number[50];                                //temp_number to Validate the number first
    char temp_email[50];                                 //temp_email to Validate the email first

    printf("\n--- Add New Contact ---\n");
    printf("Enter the name : ");
    scanf(" %[^\n]",addressBook->contacts[addressBook-> contactCount].name);

    do{
        printf("Enter the number : ");
        scanf(" %[^\n]",temp_number);

        if(is_all_digits(temp_number)==1){
            printf(RED "Error: Number contains characters rather than digits.\n" RESET);
        }

        else if(strlen(temp_number)!=10){
            printf(RED "Error: Number must be exactly 10 digits.\n" RESET);
        }

        else if(!(temp_number[0]>='6' && temp_number[0]<='9')){
            printf(RED "Error: Number must start with 6 to 9.\n" RESET);
        }

        else if(is_number_exist(addressBook, temp_number) == 1){
            printf(RED "Error: Number already exists.\n" RESET);
        }
        else{
            strcpy(addressBook->contacts[addressBook-> contactCount].phone,temp_number);
            break;
        }
    }while(1);

    do{
        printf("Enter the email : ");
        scanf(" %[^\n]",temp_email);

        int count=0;
        char *ptr=strstr(temp_email,".com");

        if(check_char(temp_email,&count)==0){
            printf(RED "Error: Email has uppercase or invalid characters.\n" RESET);
        }
        else if(count<1){
            printf(RED "Error: Email must contain '@'.\n" RESET);
        }
        else if(count>1){
            printf(RED "Error: Email cannot contain multiple '@' symbols.\n" RESET);
        }
        else if(ptr == NULL){
            printf(RED "Error: Email must end with '.com'.\n" RESET);
        }
        else if(*(ptr+4)!='\0'){
            printf(RED "Error: '.com' has invalid position.\n" RESET);
        }
        else if(is_email_exist(addressBook, temp_email) == 1){
            printf(RED "Error: Email already exists.\n" RESET);
        }
        else{
            strcpy(addressBook->contacts[addressBook-> contactCount].email,temp_email);
            break;
        }
    }while(1);

    (addressBook->contactCount)++;
    printf(GREEN "Contact added successfully!\n" RESET);
}

// Searches for a contact by name, phone, or email and displays the matched contact details.
void search_contact(struct AddressBook *addressBook)
{
    struct Contact *ptr;
    ptr=search(addressBook);
    if(ptr==NULL){
        return;
    }
    else{
        printf("\n--- Contact Details ---\n");
        printf("Name  : %s\n",ptr->name);
        printf("Phone : %s\n",ptr->phone);
        printf("Email : %s\n",ptr->email);
    }
}

// Finds a contact via search and allows the user to update their name, phone number, or email.
void edit_contact(struct AddressBook *addressBook)
{
    struct Contact *ptr;
    ptr=search(addressBook);
    if(ptr==NULL){
        return;
    }
    else{
        int choice,flag;
        char temp[50];
        do{
            flag=0;
            printf("\n--- Edit Contact ---\n");
            printf("1. Name\n");
            printf("2. Phone Number\n");
            printf("3. Email\n");
            printf("4. Cancel\n");
            printf("Enter choice: ");
            scanf("%d",&choice);
            flag=choice>0 && choice <5;
            switch(choice){
                case 1:
                    printf("Enter new name: ");
                    scanf(" %[^\n]",temp);
                    strcpy(ptr->name,temp);
                    printf(GREEN "Name edited successfully.\n" RESET);
                    break;

                case 2:
                    printf("Enter new phone number: ");
                    scanf(" %[^\n]",temp);
                    strcpy(ptr->phone,temp);
                    printf(GREEN "Phone number edited successfully.\n" RESET);
                    break;

                case 3:
                    printf("Enter new email: ");
                    scanf(" %[^\n]",temp);
                    strcpy(ptr->email,temp);
                    printf(GREEN "Email edited successfully.\n" RESET);
                    break;

                case 4:
                    return;

                default:
                    printf(RED "Invalid choice. Please enter 1-4.\n" RESET);
                    break;
            }
        }while(flag == 0);
    }
}

// Finds a contact via search, requests user confirmation, and deletes the contact from the address book.
void delete_contact(struct AddressBook *addressBook)
{
    struct Contact *ptr=NULL;
    ptr=search(addressBook);
    if(ptr==NULL){
        return;
    }
    else{
        char ch;
        int flag;
        printf("\n--- Contact to Delete ---\n");
        printf("Name  : %s\n",ptr->name);
        printf("Phone : %s\n",ptr->phone);
        printf("Email : %s\n",ptr->email);
        do{
            flag=0;
            printf("Confirm delete contact (y/n): ");
            scanf(" %c",&ch);
            flag=(ch=='y' || ch =='Y')||(ch == 'n' || ch == 'N');

            if(ch=='y' || ch =='Y'){
                strcpy(ptr->name,addressBook->contacts[addressBook->contactCount-1].name);
                strcpy(ptr->phone,addressBook->contacts[addressBook->contactCount-1].phone);
                strcpy(ptr->email,addressBook->contacts[addressBook->contactCount-1].email);
                (addressBook->contactCount)--;
                printf(GREEN "Contact deleted successfully.\n" RESET);
            }
            else if(ch == 'n' || ch == 'N'){
                printf("Deletion cancelled.\n");
                return;
            }
            else{
                printf(RED "Please enter 'y' or 'n'.\n" RESET);
            }

        }while(flag==0);
    }
}

// Displays all saved contacts in a formatted table layout.
void list_contacts(struct AddressBook *addressBook)
{
    if (addressBook->contactCount == 0) {
        printf("\nAddress book is empty.\n");
        return;
    }

    printf("\n" CYAN "Total Contacts: %d" RESET "\n", addressBook->contactCount);
    printf("+------+--------------------------------+----------------------+--------------------------------------+\n");
    printf(CYAN "| %-4s | %-30s | %-20s | %-36s |\n" RESET, "S.No", "Name", "Phone", "Email");
    printf("+------+--------------------------------+----------------------+--------------------------------------+\n");

    for (int i = 0; i < addressBook->contactCount; i++) {
        printf("| %-4d | %-30s | %-20s | %-36s |\n",
               i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
    printf("+------+--------------------------------+----------------------+--------------------------------------+\n");
}

// Validates whether the given string contains only numerical digit characters.
int is_all_digits(char *temp_number){
    for(int i=0;temp_number[i]!='\0';i++){
        if(isdigit(temp_number[i])==0){
            return 1;
        }
    }
    return 0;
}

// Validates email format by checking for '@', allowed characters, and valid symbol placement.
int check_char(char *temp_email,int *count){
    int flag=0;
    // char *ptr = NULL;
    for(int i=0;temp_email[i]!='\0';i++){
        if(temp_email[i]=='@'){
            (*count)++;
            flag =1;
            continue;
        }
        else if(flag == 1){
            if(temp_email[i]=='_')
            return 0;
            if(temp_email[i]=='-'){
                if(temp_email[i+1]=='.' || temp_email[i-1]=='@')
                return 0;
            }
        }
        else if(temp_email[i]=='.'){
            if(temp_email[i+1]=='.' || temp_email[i+1]=='@'){
                return 0;
            }
            else
            continue;
        }
        else if((temp_email[i]=='-' || temp_email[i]=='_' ||(temp_email[i]>='0' && temp_email[i]<='9'))){
            continue;
        }
        else if(temp_email[i]>='a' && temp_email[i]<='z'){
            continue;
        }
        else{
            return 0;
        }
    }
    return 1;
}

// Validates whether the phone number already exists in the address book.
int is_number_exist(struct AddressBook *addressBook, char *temp_number){
    for(int i = 0; i < addressBook->contactCount; i++){
        if(strcmp(addressBook->contacts[i].phone, temp_number) == 0){
            return 1;
        }
    }
    return 0;
}

// Validates whether the email already exists in the address book.
int is_email_exist(struct AddressBook *addressBook, char *temp_email){
    for(int i = 0; i < addressBook->contactCount; i++){
        if(strcmp(addressBook->contacts[i].email, temp_email) == 0){
            return 1;
        }
    }
    return 0;
}

// Queries contacts by name, phone, or email and returns a pointer to the matching contact.
struct Contact *search(struct AddressBook *addressBook){
    addressBook->ir_size=0;
    char temp[50];
    int choice,flag=0;
    do{
        printf("\n--- Search Contact ---\n");
        printf("1. Name\n");
        printf("2. Phone Number\n");
        printf("3. Email\n");
        printf("4. Cancel\n");
        printf("Enter choice: ");
        scanf("%d",&choice);
        flag=choice>0 && choice<5;
        switch (choice)
        {
            case 1: 
                printf("Enter name: ");
                scanf(" %[^\n]",temp);
                for(int i=0;addressBook->contactCount>i;i++){
                    if(strcmp(addressBook->contacts[i].name,temp)==0){
                        addressBook->index_record[addressBook->ir_size]=i;
                        (addressBook->ir_size)++;
                    }
                }
                break;

            case 2: 
                printf("Enter phone number: ");
                scanf(" %[^\n]",temp);
                for(int i=0;addressBook->contactCount>i;i++){
                    if(strcmp(addressBook->contacts[i].phone,temp)==0){
                        return &addressBook->contacts[i];
                    }
                }
                break;

            case 3: 
                printf("Enter email: ");
                scanf(" %[^\n]",temp);
                for(int i=0;addressBook->contactCount>i;i++){
                    if(strcmp(addressBook->contacts[i].email,temp)==0){
                        return &addressBook->contacts[i];
                    }
                }
                break;

            case 4:
                return NULL;
            
            default:
                printf(RED "Invalid choice. Please enter 1-4.\n" RESET);
                break;
        }
    }while(flag == 0);

    //If only single name is present return.
    if(addressBook->ir_size==1){                                            
        return &addressBook->contacts[addressBook->index_record[0]];
    }
    
    //For multiple same Names are present display a choice
    if(addressBook->ir_size!=0){
        printf("\n" CYAN "Multiple matches found:" RESET "\n");
        printf("+--------+--------------------------------+----------------------+--------------------------------------+\n");
        printf(CYAN "| %-6s | %-30s | %-20s | %-36s |\n" RESET, "Choice", "Name", "Phone", "Email");
        printf("+--------+--------------------------------+----------------------+--------------------------------------+\n");
        for(int i=0;i<addressBook->ir_size;i++){
            int idx = addressBook->index_record[i];
            printf("| %-6d | %-30s | %-20s | %-36s |\n",
                   i + 1,
                   addressBook->contacts[idx].name,
                   addressBook->contacts[idx].phone,
                   addressBook->contacts[idx].email);
        }
        printf("+--------+--------------------------------+----------------------+--------------------------------------+\n");
        
        do{
            printf("Select contact (1-%d): ", addressBook->ir_size);
            scanf("%d",&choice);
            if(choice>0 && choice<=addressBook->ir_size){
                return &addressBook->contacts[addressBook->index_record[choice-1]];
            }
            else
                printf(RED "Invalid choice. Please select 1-%d.\n" RESET, addressBook->ir_size);
        }while(1);
    }
    printf(RED "Contact not found.\n" RESET);
    return NULL;
}

// Writes all contacts currently in memory to the database.csv file.
void save_contacts_to_file(struct AddressBook *addressBook){
	FILE *fp;
    fp = fopen("database.csv", "w");
    if (fp == NULL)
    {
        printf(RED "Unable to open database.csv\n" RESET);
        return;
    }

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }

    fclose(fp);
}

// Reads saved contacts from database.csv and populates the address book on startup.
void load_contacts_from_file(struct AddressBook *addressBook)
{
    FILE *fp;
    fp = fopen("database.csv", "r");
    if (fp == NULL)
    {
        printf(YELLOW "database.csv not found\n" RESET);
        return;
    }

    addressBook->contactCount = 0;
    while (fscanf(fp," %[^,],%[^,],%[^\n]",
                  addressBook->contacts[addressBook->contactCount].name,
                  addressBook->contacts[addressBook->contactCount].phone,
                  addressBook->contacts[addressBook->contactCount].email) != EOF)
    {
        addressBook->contactCount++;
    }

    fclose(fp);
}