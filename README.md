# Address Book Management System

A menu-driven command-line Address Book application written in C using structures, input validation, and CSV file persistence.

> All source files are located in [`Addressbook_skeleton/`](./Addressbook_skeleton/). See [`Addressbook_skeleton/README.md`](./Addressbook_skeleton/README.md) for full details.

---

## Objective

To build a terminal-based contact manager in C that demonstrates `struct`-based data modeling, modular code organization across `.h` and `.c` files, input validation, and persistent CSV storage.

---

## How It Works

1. On startup, the program loads existing contacts from `Addressbook_skeleton/database.csv` into an in-memory `AddressBook` structure (up to 100 contacts).
2. A menu loop in `main.c` lets the user **Add**, **Search**, **Edit**, **Delete**, or **List** contacts.
3. On exit (option `6`), all in-memory contacts are written back to `database.csv`.

---

## Quick Start

```bash
cd Addressbook_skeleton
gcc main.c addressbook.c -o addressbook
```

Run on Windows:
```powershell
.\addressbook.exe
```

Run on Linux / macOS:
```bash
./addressbook
```
