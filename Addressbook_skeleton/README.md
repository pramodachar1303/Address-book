# Address Book Management System

A menu-driven command-line Address Book application written in C to manage contacts using structures, input validation, and CSV file persistence.

---

## Objective

The objective of this project is to build a reliable, easy-to-use terminal-based contact manager in C while practicing core programming concepts including `struct` data modeling, modular header/source organization, string validation, and persistent file I/O.

---

## How It Works

1. **Startup & Loading**: Initializes an `AddressBook` structure (maximum capacity of 100 contacts) and loads existing records from `database.csv` into memory using `load_contacts_from_file()`.
2. **Interactive Menu Loop**: Presents a color-coded CLI menu (`1`–`6`) in `main.c` and dispatches user actions to functions in `addressbook.c`.
3. **In-Memory Operations & Validation**: Supports adding, searching, editing, deleting, and listing contacts with input validation to prevent malformed or duplicate phone numbers and emails.
4. **Saving & Exit**: When option `6` (Exit) is selected, `save_contacts_to_file()` writes all contacts in memory back to `database.csv`.

---

## Features

- **Add Contact**: Create new contacts (up to 100 total) with input validation:
  - **Phone**: Must contain only digits, be exactly 10 digits long, start with `6`–`9`, and be unique.
  - **Email**: Must use lowercase/allowed characters, contain exactly one `@`, end with `.com`, and be unique.
- **Search Contact**: Search stored contacts by **Name**, **Phone Number**, or **Email** (displays a selection table if multiple contacts share the same name).
- **Edit Contact**: Locate an existing contact and update its **Name**, **Phone Number**, or **Email**.
- **Delete Contact**: Locate a contact and remove it safely after a `y/n` confirmation prompt.
- **List Contacts**: View all saved contacts in a formatted terminal table.
- **File Persistence**: Automatically loads contacts from `database.csv` on startup and saves changes to `database.csv` on exit.

---

## Project Structure

- `main.c` - Entry point containing the startup loader, interactive menu loop, and exit save flow.
- `addressbook.c` - Implementation of contact CRUD operations, search, validation helpers, and CSV file I/O.
- `addressbook.h` - Structure definitions (`struct Contact`, `struct AddressBook`), ANSI color macros, and function prototypes.
- `database.csv` - CSV file storing contact records (`name,phone,email`).
- `README.md` - Project documentation.
- `.gitignore` - Git ignore rules for compiled binaries and object files.

---

## How to Compile & Run

### 1. Compile

Open your terminal in the `Addressbook_skeleton` folder and run:

```bash
gcc main.c addressbook.c -o addressbook
```

### 2. Run

On Windows:
```powershell
.\addressbook.exe
```

On Linux / macOS:
```bash
./addressbook
```

---

## What I Learned

- Modeling real-world records with `struct` in C (`Contact` and `AddressBook`).
- Performing CSV file I/O operations (`fopen`, `fscanf`, `fprintf`, `fclose`).
- String manipulation and character-level validation using `<string.h>` and `<ctype.h>`.
- Organizing C programs cleanly across header (`.h`) and source (`.c`) files.
