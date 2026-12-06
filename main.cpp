#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// File used to persistently store contact records
const std::string CONTACTS_FILE = "contacts.txt";

// Represents a single contact entry
class Contact {
public:
    int id;
    std::string fullName;
    std::string phoneNumber;
    std::string email;
    std::string homeAddress;

    Contact(int contactId, const std::string& name, const std::string& phone,
            const std::string& emailAddr, const std::string& address)
        : id(contactId),
          fullName(name),
          phoneNumber(phone),
          email(emailAddr),
          homeAddress(address) {}
};

// Trims leading and trailing whitespace
std::string trim(const std::string& text) {
    size_t start = text.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return "";
    }
    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
}

// Converts a string to lowercase for case-insensitive search
std::string toLowerCase(const std::string& text) {
    std::string result = text;
    for (char& ch : result) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return result;
}

// Reads a valid integer from stdin; returns false on EOF
bool readInt(const std::string& prompt, int& outValue) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            return false;
        }

        std::istringstream iss(line);
        int value = 0;
        char extra = '\0';
        if ((iss >> value) && !(iss >> extra)) {
            outValue = value;
            return true;
        }

        std::cout << "Invalid input! Please enter a valid integer.\n";
    }
}

// Reads a non-empty text field without '|' (file delimiter); returns false on EOF
bool readNonEmptyField(const std::string& prompt, std::string& outText) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            return false;
        }

        std::string cleaned = trim(line);
        if (cleaned.empty()) {
            std::cout << "This field cannot be empty. Please try again.\n";
            continue;
        }
        if (cleaned.find('|') != std::string::npos) {
            std::cout << "The '|' character is not allowed. Please try again.\n";
            continue;
        }

        outText = cleaned;
        return true;
    }
}

// Validates and reads a phone number (7-15 digits, optional leading '+' and separators)
bool readValidPhone(const std::string& prompt, std::string& outPhone) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            return false;
        }

        std::string cleaned = trim(line);
        int digitCount = 0;
        bool validChars = !cleaned.empty();

        for (size_t i = 0; i < cleaned.size(); ++i) {
            unsigned char ch = static_cast<unsigned char>(cleaned[i]);
            if (std::isdigit(ch)) {
                digitCount++;
            } else if ((ch == '+' && i == 0) || ch == '-' || ch == ' ') {
                continue;
            } else {
                validChars = false;
                break;
            }
        }

        if (validChars && digitCount >= 7 && digitCount <= 15) {
            outPhone = cleaned;
            return true;
        }

        std::cout << "Invalid phone number! Enter 7 to 15 digits (optional +, -, spaces).\n";
    }
}

// Validates basic email format (user@domain.ext, no spaces or '|')
bool isValidEmailFormat(const std::string& email) {
    if (email.empty() || email.find(' ') != std::string::npos ||
        email.find('|') != std::string::npos) {
        return false;
    }

    size_t atPos = email.find('@');
    if (atPos == std::string::npos || atPos == 0 || atPos != email.rfind('@')) {
        return false;
    }

    std::string domain = email.substr(atPos + 1);
    size_t dotPos = domain.find('.');
    if (dotPos == std::string::npos || dotPos == 0 || dotPos == domain.size() - 1) {
        return false;
    }
    if (domain.back() == '.') {
        return false;
    }
    return true;
}

// Reads and validates an email address; returns false on EOF
bool readValidEmail(const std::string& prompt, std::string& outEmail) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            return false;
        }

        std::string cleaned = trim(line);
        if (isValidEmailFormat(cleaned)) {
            outEmail = cleaned;
            return true;
        }

        std::cout << "Invalid email address! Example format: name@example.com\n";
    }
}

// Reads yes/no confirmation; returns false on EOF
bool readYesNo(const std::string& prompt, bool& outYes) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            return false;
        }

        std::string cleaned = toLowerCase(trim(line));
        if (cleaned == "y" || cleaned == "yes") {
            outYes = true;
            return true;
        }
        if (cleaned == "n" || cleaned == "no") {
            outYes = false;
            return true;
        }

        std::cout << "Invalid choice! Please enter 'y' or 'n'.\n";
    }
}

// Prints a single contact cleanly
void printContact(const Contact& c) {
    std::cout << "----------------------------------------\n";
    std::cout << "Contact ID   : " << c.id << "\n";
    std::cout << "Full Name    : " << c.fullName << "\n";
    std::cout << "Phone Number : " << c.phoneNumber << "\n";
    std::cout << "Email        : " << c.email << "\n";
    std::cout << "Home Address : " << c.homeAddress << "\n";
}

// Manages contacts in memory and synchronizes persistently with contacts.txt
class ContactManager {
private:
    std::vector<Contact> contacts;
    std::string filePath;

    int findIndexById(int id) const {
        for (size_t i = 0; i < contacts.size(); ++i) {
            if (contacts[i].id == id) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

public:
    explicit ContactManager(const std::string& path = CONTACTS_FILE) : filePath(path) {
        loadFromFile();
    }

    // Automatically loads existing contacts from contacts.txt at startup
    void loadFromFile() {
        std::ifstream inFile(filePath);
        if (!inFile.is_open()) {
            return;
        }

        contacts.clear();
        std::string line;
        while (std::getline(inFile, line)) {
            if (trim(line).empty()) {
                continue;
            }

            std::istringstream iss(line);
            std::string idStr, name, phone, email, address;

            if (std::getline(iss, idStr, '|') &&
                std::getline(iss, name, '|') &&
                std::getline(iss, phone, '|') &&
                std::getline(iss, email, '|') &&
                std::getline(iss, address)) {
                try {
                    int id = std::stoi(idStr);
                    if (id > 0 && findIndexById(id) == -1) {
                        contacts.emplace_back(id, name, phone, email, address);
                    }
                } catch (...) {
                    // Ignore malformed lines safely
                    continue;
                }
            }
        }
    }

    // Saves all contacts to contacts.txt, preserving all loaded and newly added records
    bool saveToFile(bool showMessage = false) const {
        std::ofstream outFile(filePath, std::ios::trunc);
        if (!outFile.is_open()) {
            std::cerr << "Error: Could not open '" << filePath << "' for saving.\n";
            return false;
        }

        for (const auto& c : contacts) {
            outFile << c.id << "|"
                    << c.fullName << "|"
                    << c.phoneNumber << "|"
                    << c.email << "|"
                    << c.homeAddress << "\n";
        }

        if (showMessage) {
            std::cout << "All " << contacts.size() << " contact(s) saved to '"
                      << filePath << "'.\n";
        }
        return true;
    }

    // Option 1: Add a new contact with validation and duplicate ID prevention
    bool addContact() {
        std::cout << "\n--- Add New Contact ---\n";

        int id = 0;
        while (true) {
            if (!readInt("Enter Contact ID (positive number): ", id)) {
                return false;
            }
            if (id <= 0) {
                std::cout << "Contact ID must be a positive integer.\n";
                continue;
            }
            if (findIndexById(id) != -1) {
                std::cout << "Duplicate Contact ID! ID " << id
                          << " already exists. Please enter a unique ID.\n";
                continue;
            }
            break;
        }

        std::string name, phone, email, address;
        if (!readNonEmptyField("Enter Full Name: ", name)) return false;
        if (!readValidPhone("Enter Phone Number: ", phone)) return false;
        if (!readValidEmail("Enter Email Address: ", email)) return false;
        if (!readNonEmptyField("Enter Home Address: ", address)) return false;

        contacts.emplace_back(id, name, phone, email, address);

        if (saveToFile()) {
            std::cout << "\nContact added and automatically saved to '" << filePath << "'!\n";
        }
        return true;
    }

    // Option 2: Display all stored contacts
    void viewAllContacts() const {
        std::cout << "\n--- All Contacts (" << contacts.size() << ") ---\n";
        if (contacts.empty()) {
            std::cout << "No contacts available.\n";
            return;
        }

        for (const auto& c : contacts) {
            printContact(c);
        }
        std::cout << "----------------------------------------\n";
    }

    // Option 3: Search contacts by name or phone number
    bool searchContact() const {
        std::cout << "\n--- Search Contact ---\n";
        if (contacts.empty()) {
            std::cout << "No contacts available to search.\n";
            return true;
        }

        std::cout << "1. Search by Full Name\n";
        std::cout << "2. Search by Phone Number\n";

        int mode = 0;
        if (!readInt("Choose search option (1-2): ", mode)) {
            return false;
        }
        if (mode != 1 && mode != 2) {
            std::cout << "Invalid search option! Returning to main menu.\n";
            return true;
        }

        std::string query;
        if (!readNonEmptyField(mode == 1 ? "Enter name to search: " : "Enter phone number to search: ", query)) {
            return false;
        }

        std::string lowerQuery = toLowerCase(query);
        int matchCount = 0;

        for (const auto& c : contacts) {
            bool matched = false;
            if (mode == 1) {
                matched = toLowerCase(c.fullName).find(lowerQuery) != std::string::npos;
            } else {
                matched = c.phoneNumber.find(query) != std::string::npos;
            }

            if (matched) {
                printContact(c);
                matchCount++;
            }
        }

        if (matchCount == 0) {
            std::cout << "No matching contact found for \"" << query << "\".\n";
        } else {
            std::cout << "----------------------------------------\n";
            std::cout << "Found " << matchCount << " matching contact(s).\n";
        }
        return true;
    }

    // Option 4: Delete a contact by ID after user confirmation
    bool deleteContact() {
        std::cout << "\n--- Delete Contact ---\n";
        if (contacts.empty()) {
            std::cout << "No contacts available to delete.\n";
            return true;
        }

        int id = 0;
        if (!readInt("Enter Contact ID to delete: ", id)) {
            return false;
        }

        int idx = findIndexById(id);
        if (idx == -1) {
            std::cout << "Contact with ID " << id << " not found.\n";
            return true;
        }

        printContact(contacts[idx]);
        std::cout << "----------------------------------------\n";

        bool confirmed = false;
        if (!readYesNo("Are you sure you want to delete this contact? (y/n): ", confirmed)) {
            return false;
        }

        if (confirmed) {
            contacts.erase(contacts.begin() + idx);
            if (saveToFile()) {
                std::cout << "Contact ID " << id << " deleted and file updated.\n";
            }
        } else {
            std::cout << "Deletion cancelled.\n";
        }
        return true;
    }
};

void displayMenu() {
    std::cout << "\n===== Contact Management System =====\n";
    std::cout << "1. Add Contact\n";
    std::cout << "2. View All Contacts\n";
    std::cout << "3. Search Contact\n";
    std::cout << "4. Delete Contact\n";
    std::cout << "5. Save to File (Automatic)\n";
    std::cout << "6. Exit\n";
    std::cout << "=====================================\n";
}

int main() {
    ContactManager manager;
    int choice = 0;

    std::cout << "Welcome to the Contact Management System!\n";

    while (true) {
        displayMenu();
        if (!readInt("Enter your choice (1-6): ", choice)) {
            manager.saveToFile();
            std::cout << "\nInput stream closed. Exiting.\n";
            break;
        }

        switch (choice) {
            case 1:
                if (!manager.addContact()) {
                    manager.saveToFile();
                    std::cout << "\nInput stream closed. Exiting.\n";
                    return 0;
                }
                break;
            case 2:
                manager.viewAllContacts();
                break;
            case 3:
                if (!manager.searchContact()) {
                    manager.saveToFile();
                    std::cout << "\nInput stream closed. Exiting.\n";
                    return 0;
                }
                break;
            case 4:
                if (!manager.deleteContact()) {
                    manager.saveToFile();
                    std::cout << "\nInput stream closed. Exiting.\n";
                    return 0;
                }
                break;
            case 5:
                manager.saveToFile(true);
                break;
            case 6:
                manager.saveToFile(true);
                std::cout << "Goodbye!\n";
                return 0;
            default:
                std::cout << "\nInvalid choice! Please select an option between 1 and 6.\n";
                break;
        }
    }

    return 0;
}
