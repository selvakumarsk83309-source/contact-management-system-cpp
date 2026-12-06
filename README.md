# Contact Management System (C++)

A file-based Contact Management System developed using C++ with add, view, search, delete, and automatic data storage features.

## Features

- **Add Contacts**: Stores Contact ID, Full Name, Phone Number, Email Address, and Home Address with validation and duplicate ID prevention
- **View All Contacts**: Displays all saved contacts cleanly
- **Search Contacts**: Supports searching by Full Name (case-insensitive) or Phone Number
- **Delete Contacts**: Removes a contact by Contact ID after confirmation and handles missing IDs safely
- **Automatic Persistent Storage**: Uses `fstream` (`contacts.txt`) to load existing contacts automatically on startup and save changes automatically so data persists across restarts
- **Modular OOP Design**: Implemented using `Contact` and `ContactManager` classes, `std::vector`, helper validation functions, and clear comments

## Project Structure

```text
contact-management-system-cpp/
├── main.cpp       # Main C++ source code
├── README.md      # Project documentation
├── .gitignore     # Ignores compiled executables, contacts.txt, and IDE/OS artifacts
└── LICENSE        # MIT License
```

## Prerequisites

- A C++ compiler such as `g++` (GCC / MinGW-w64) supporting C++17 or newer

## Build & Run

Compile the program with `g++`:

```bash
g++ -Wall -Wextra -std=c++17 main.cpp -o contact_manager
```

Run the executable:

- **Windows (PowerShell / CMD)**:
  ```powershell
  .\contact_manager.exe
  ```
- **Linux / macOS**:
  ```bash
  ./contact_manager
  ```

## Menu Options

```text
===== Contact Management System =====
1. Add Contact
2. View All Contacts
3. Search Contact
4. Delete Contact
5. Save to File (Automatic)
6. Exit
=====================================
```

## License

This project is licensed under the [MIT License](LICENSE).
