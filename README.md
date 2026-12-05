# 📇 BookPhone

A console phone book in modern C++ (C++20) that I wrote to practise object-oriented design.

## Features

- Add **personal** contacts (with a nickname) or **business** contacts (with a company)
- Remove a contact by name
- Find contacts by name or phone number
- Show all contacts
- Save the phone book to `phonebook.txt`

## Design

- `Contact`: base class with a name, a phone and virtual `display()` / `serialize()`
- Two derived classes add a nickname or a company and override both methods
- `PhoneBook` owns the contacts and handles add, remove, find and save
- `Menu` runs the console loop

## Build and run

```bash
cmake -B build
cmake --build build
./build/bookphone
```

Requires CMake 3.20+ and a C++20 compiler.
