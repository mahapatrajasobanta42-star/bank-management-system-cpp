/**
 * @file main.cpp
 * @brief Bank Management System - A complete, production-quality console application
 *        written in C++ using Object-Oriented Programming (OOP) and File Handling.
 * 
 * Features:
 *  - Interactive menu-driven console application.
 *  - Fully encapsulated BankAccount and Transaction classes.
 *  - Binary file handling for permanent storage ("accounts.dat" and "transactions.dat").
 *  - Strict data validation (Aadhaar, Mobile, Email, Dates, and Minimum Balances).
 *  - Clean tabular formatting using <iomanip>.
 *  - Full transaction history support including transfers.
 *  - Complies with C++17 and compatible with Code::Blocks, Dev-C++, VS Code, and MinGW.
 * 
 * Author: Antigravity AI
 * Date: 2026-06-26
 */

#define _CRT_SECURE_NO_WARNINGS // Suppress MSVC localtime warnings
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <limits>
#include <ctime>
#include <cstring>
#include <cctype>

// ANSI Colors for Console Styling
#define COLOR_RESET   "\033[0m"
#define COLOR_RED     "\033[1;31m"
#define COLOR_GREEN   "\033[1;32m"
#define COLOR_YELLOW  "\033[1;33m"
#define COLOR_BLUE    "\033[1;34m"
#define COLOR_CYAN    "\033[1;36m"
#define COLOR_WHITE   "\033[1;37m"

// Banking Constraints
const double MIN_BALANCE_SAVINGS = 500.0;
const double MIN_BALANCE_CURRENT = 1000.0;
const char ACCOUNTS_FILE[] = "accounts.dat";
const char TRANSACTIONS_FILE[] = "transactions.dat";

// ==========================================
//            VALIDATION FUNCTIONS
// ==========================================

/**
 * @brief Trim leading and trailing whitespaces from a string.
 */
std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

/**
 * @brief Checks if a string contains only alphabetic characters and spaces.
 */
bool isOnlyLettersAndSpaces(const std::string& str) {
    if (str.empty()) return false;
    for (char c : str) {
        if (!std::isalpha(c) && !std::isspace(c)) {
            return false;
        }
    }
    return true;
}

/**
 * @brief Checks if a string contains only digits.
 */
bool isOnlyDigits(const std::string& str) {
    if (str.empty()) return false;
    for (char c : str) {
        if (!std::isdigit(c)) {
            return false;
        }
    }
    return true;
}

/**
 * @brief Check if year is a leap year.
 */
bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

/**
 * @brief Validates if the date string is in DD/MM/YYYY format and represents a real date.
 */
bool isValidDate(const std::string& dateStr) {
    std::string cleanDate = trim(dateStr);
    if (cleanDate.length() != 10) return false;
    if (cleanDate[2] != '/' || cleanDate[5] != '/') return false;

    std::string dd = cleanDate.substr(0, 2);
    std::string mm = cleanDate.substr(3, 2);
    std::string yyyy = cleanDate.substr(6, 4);

    if (!isOnlyDigits(dd) || !isOnlyDigits(mm) || !isOnlyDigits(yyyy)) return false;

    int day = std::stoi(dd);
    int month = std::stoi(mm);
    int year = std::stoi(yyyy);

    if (year < 1900 || year > 2026) return false;
    if (month < 1 || month > 12) return false;

    int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (month == 2 && isLeapYear(year)) {
        daysInMonth[1] = 29;
    }

    if (day < 1 || day > daysInMonth[month - 1]) return false;

    return true;
}

/**
 * @brief Simple email validator checking presence of '@' and '.' in correct order.
 */
bool isValidEmail(const std::string& email) {
    std::string cleanEmail = trim(email);
    size_t atPos = cleanEmail.find('@');
    size_t dotPos = cleanEmail.find('.', atPos);
    
    if (atPos == std::string::npos || dotPos == std::string::npos) return false;
    if (atPos == 0 || dotPos == atPos + 1 || dotPos == cleanEmail.length() - 1) return false;
    
    return true;
}

/**
 * @brief Validates if the mobile number is exactly 10 digits.
 */
bool isValidMobile(const std::string& mobile) {
    std::string cleanMobile = trim(mobile);
    return (cleanMobile.length() == 10 && isOnlyDigits(cleanMobile));
}

/**
 * @brief Validates if the Aadhaar number is exactly 12 digits.
 */
bool isValidAadhaar(const std::string& aadhaar) {
    std::string cleanAadhaar = trim(aadhaar);
    return (cleanAadhaar.length() == 12 && isOnlyDigits(cleanAadhaar));
}

/**
 * @brief Helper to convert string to uppercase for normalization.
 */
std::string toUpperCase(std::string str) {
    std::transform(str.begin(), str.end(), str.begin(), ::toupper);
    return trim(str);
}

/**
 * @brief Helper function to get safe user input line.
 */
std::string getLineInput() {
    std::string input;
    std::getline(std::cin, input);
    return trim(input);
}

// ==========================================
//            TRANSACTION CLASS
// ==========================================
class Transaction {
private:
    long long accountNumber;
    long long transactionId;
    char dateTime[30];
    char type[20];       // "DEPOSIT", "WITHDRAWAL", "TRANSFER TO", "TRANSFER FROM"
    double amount;
    double balanceAfter;
    long long targetAccount; // -1 if not a transfer

public:
    // Default constructor needed for file read
    Transaction() {
        accountNumber = 0;
        transactionId = 0;
        std::strcpy(dateTime, "");
        std::strcpy(type, "");
        amount = 0.0;
        balanceAfter = 0.0;
        targetAccount = -1;
    }

    Transaction(long long accNum, long long txnId, const std::string& txnType, double amt, double balAfter, long long targetAcc = -1) {
        accountNumber = accNum;
        transactionId = txnId;
        amount = amt;
        balanceAfter = balAfter;
        targetAccount = targetAcc;

        std::strncpy(type, txnType.c_str(), sizeof(type) - 1);
        type[sizeof(type) - 1] = '\0';

        // Fetch current system time
        std::time_t now = std::time(nullptr);
        std::tm* ltm = std::localtime(&now);
        char buffer[30];
        std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", ltm);
        std::strncpy(dateTime, buffer, sizeof(dateTime) - 1);
        dateTime[sizeof(dateTime) - 1] = '\0';
    }

    long long getAccountNumber() const { return accountNumber; }
    long long getTransactionId() const { return transactionId; }
    double getAmount() const { return amount; }
    double getBalanceAfter() const { return balanceAfter; }
    const char* getDateTime() const { return dateTime; }
    const char* getType() const { return type; }
    long long getTargetAccount() const { return targetAccount; }

    /**
     * @brief Save transaction record to "transactions.dat"
     */
    void saveToFile() const {
        std::ofstream outFile(TRANSACTIONS_FILE, std::ios::binary | std::ios::app);
        if (outFile) {
            outFile.write(reinterpret_cast<const char*>(this), sizeof(Transaction));
            outFile.close();
        } else {
            std::cerr << COLOR_RED << "Error: Unable to open " << TRANSACTIONS_FILE << " for writing transaction history!" << COLOR_RESET << std::endl;
        }
    }

    /**
     * @brief Displays the transaction record in a formatted table row.
     */
    void displayRow() const {
        std::cout << "| " << std::left << std::setw(12) << transactionId
                  << "| " << std::setw(21) << dateTime
                  << "| " << std::setw(16) << type
                  << "| " << std::right << std::setw(12) << std::fixed << std::setprecision(2) << amount
                  << " | " << std::setw(14) << balanceAfter << " | ";
        if (targetAccount != -1) {
            std::cout << std::left << std::setw(15) << targetAccount;
        } else {
            std::cout << std::left << std::setw(15) << "N/A";
        }
        std::cout << " |" << std::endl;
    }
};

/**
 * @brief Helper function to get the next sequential transaction ID.
 */
long long getNextTransactionId() {
    std::ifstream file(TRANSACTIONS_FILE, std::ios::binary);
    if (!file) return 10001; // Start sequence at 10001
    file.seekg(0, std::ios::end);
    long long size = file.tellg();
    long long count = size / sizeof(Transaction);
    return 10001 + count;
}


// ==========================================
//            BANKACCOUNT CLASS
// ==========================================
class BankAccount {
private:
    long long accountNumber;
    char customerName[50];
    char fathersName[50];
    char gender[10];
    char dob[15]; // DD/MM/YYYY
    char mobileNumber[15];
    char email[50];
    char address[100];
    char aadhaarNumber[16];
    char accountType[10]; // "SAVINGS" or "CURRENT"
    double balance;

public:
    BankAccount() {
        accountNumber = 0;
        std::strcpy(customerName, "");
        std::strcpy(fathersName, "");
        std::strcpy(gender, "");
        std::strcpy(dob, "");
        std::strcpy(mobileNumber, "");
        std::strcpy(email, "");
        std::strcpy(address, "");
        std::strcpy(aadhaarNumber, "");
        std::strcpy(accountType, "");
        balance = 0.0;
    }

    // Getters
    long long getAccountNumber() const { return accountNumber; }
    const char* getCustomerName() const { return customerName; }
    const char* getFathersName() const { return fathersName; }
    const char* getGender() const { return gender; }
    const char* getDob() const { return dob; }
    const char* getMobileNumber() const { return mobileNumber; }
    const char* getEmail() const { return email; }
    const char* getAddress() const { return address; }
    const char* getAadhaarNumber() const { return aadhaarNumber; }
    const char* getAccountType() const { return accountType; }
    double getBalance() const { return balance; }

    // Setters / Updates
    void setBalance(double bal) { balance = bal; }

    /**
     * @brief Inputs account details from the user with comprehensive validation.
     */
    void inputDetails(long long accNum) {
        accountNumber = accNum;

        std::cout << COLOR_CYAN << "Creating Account: #" << accountNumber << COLOR_RESET << std::endl;

        // Customer Name
        while (true) {
            std::cout << "Enter Customer Name: ";
            std::string name = getLineInput();
            if (isOnlyLettersAndSpaces(name)) {
                std::strncpy(customerName, name.c_str(), sizeof(customerName) - 1);
                customerName[sizeof(customerName) - 1] = '\0';
                break;
            }
            std::cout << COLOR_RED << "Invalid Name. Name should only contain letters and spaces." << COLOR_RESET << std::endl;
        }

        // Father's Name
        while (true) {
            std::cout << "Enter Father's Name: ";
            std::string name = getLineInput();
            if (isOnlyLettersAndSpaces(name)) {
                std::strncpy(fathersName, name.c_str(), sizeof(fathersName) - 1);
                fathersName[sizeof(fathersName) - 1] = '\0';
                break;
            }
            std::cout << COLOR_RED << "Invalid Name. Name should only contain letters and spaces." << COLOR_RESET << std::endl;
        }

        // Gender
        while (true) {
            std::cout << "Enter Gender (Male/Female/Other): ";
            std::string gen = getLineInput();
            std::string normGen = toUpperCase(gen);
            if (normGen == "MALE" || normGen == "FEMALE" || normGen == "OTHER") {
                // Store nicely formatted
                std::string formattedGen = (normGen == "MALE") ? "Male" : (normGen == "FEMALE" ? "Female" : "Other");
                std::strncpy(gender, formattedGen.c_str(), sizeof(gender) - 1);
                gender[sizeof(gender) - 1] = '\0';
                break;
            }
            std::cout << COLOR_RED << "Invalid Gender. Choose from Male, Female, or Other." << COLOR_RESET << std::endl;
        }

        // Date of Birth
        while (true) {
            std::cout << "Enter Date of Birth (DD/MM/YYYY): ";
            std::string birthDate = getLineInput();
            if (isValidDate(birthDate)) {
                std::strncpy(dob, birthDate.c_str(), sizeof(dob) - 1);
                dob[sizeof(dob) - 1] = '\0';
                break;
            }
            std::cout << COLOR_RED << "Invalid Date. Use DD/MM/YYYY format with valid calendar limits." << COLOR_RESET << std::endl;
        }

        // Mobile Number
        while (true) {
            std::cout << "Enter 10-digit Mobile Number: ";
            std::string mob = getLineInput();
            if (isValidMobile(mob)) {
                std::strncpy(mobileNumber, mob.c_str(), sizeof(mobileNumber) - 1);
                mobileNumber[sizeof(mobileNumber) - 1] = '\0';
                break;
            }
            std::cout << COLOR_RED << "Invalid Mobile Number. Enter exactly 10 digits." << COLOR_RESET << std::endl;
        }

        // Email
        while (true) {
            std::cout << "Enter Email Address: ";
            std::string em = getLineInput();
            if (isValidEmail(em)) {
                std::strncpy(email, em.c_str(), sizeof(email) - 1);
                email[sizeof(email) - 1] = '\0';
                break;
            }
            std::cout << COLOR_RED << "Invalid Email Format. (e.g., customer@bank.com)" << COLOR_RESET << std::endl;
        }

        // Address
        while (true) {
            std::cout << "Enter Address: ";
            std::string addr = getLineInput();
            if (!addr.empty()) {
                std::strncpy(address, addr.c_str(), sizeof(address) - 1);
                address[sizeof(address) - 1] = '\0';
                break;
            }
            std::cout << COLOR_RED << "Address cannot be empty." << COLOR_RESET << std::endl;
        }

        // Aadhaar Number
        while (true) {
            std::cout << "Enter 12-digit Aadhaar Number: ";
            std::string aadh = getLineInput();
            if (isValidAadhaar(aadh)) {
                std::strncpy(aadhaarNumber, aadh.c_str(), sizeof(aadhaarNumber) - 1);
                aadhaarNumber[sizeof(aadhaarNumber) - 1] = '\0';
                break;
            }
            std::cout << COLOR_RED << "Invalid Aadhaar Number. Enter exactly 12 digits." << COLOR_RESET << std::endl;
        }

        // Account Type
        std::string finalType;
        while (true) {
            std::cout << "Enter Account Type (Savings / Current): ";
            std::string type = getLineInput();
            std::string normType = toUpperCase(type);
            if (normType == "SAVINGS" || normType == "CURRENT") {
                finalType = (normType == "SAVINGS") ? "Savings" : "Current";
                std::strncpy(accountType, finalType.c_str(), sizeof(accountType) - 1);
                accountType[sizeof(accountType) - 1] = '\0';
                break;
            }
            std::cout << COLOR_RED << "Invalid Type. Choose Savings or Current." << COLOR_RESET << std::endl;
        }

        // Opening Balance
        double minRequired = (finalType == "Savings") ? MIN_BALANCE_SAVINGS : MIN_BALANCE_CURRENT;
        while (true) {
            std::cout << "Enter Opening Balance (Min ₹" << minRequired << "): ₹";
            double bal;
            if (std::cin >> bal) {
                if (bal >= minRequired) {
                    balance = bal;
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    break;
                }
                std::cout << COLOR_RED << "Opening Balance is below the minimum required amount of ₹" << minRequired << COLOR_RESET << std::endl;
            } else {
                std::cout << COLOR_RED << "Invalid number input." << COLOR_RESET << std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        }
    }

    /**
     * @brief Menu-driven function to update specific customer details.
     */
    void updateDetails() {
        int choice;
        do {
            std::cout << "\n" << COLOR_CYAN << "--- Update Menu for Account #" << accountNumber << " ---" << COLOR_RESET << std::endl;
            std::cout << "1. Update Customer Name" << std::endl;
            std::cout << "2. Update Father's Name" << std::endl;
            std::cout << "3. Update Gender" << std::endl;
            std::cout << "4. Update Date of Birth" << std::endl;
            std::cout << "5. Update Mobile Number" << std::endl;
            std::cout << "6. Update Email" << std::endl;
            std::cout << "7. Update Address" << std::endl;
            std::cout << "8. Update Aadhaar Number" << std::endl;
            std::cout << "9. Return to Main Menu" << std::endl;
            std::cout << "Select Field to Modify: ";
            
            if (!(std::cin >> choice)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << COLOR_RED << "Invalid selection. Please enter a number." << COLOR_RESET << std::endl;
                continue;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            switch (choice) {
                case 1: {
                    while (true) {
                        std::cout << "Enter New Customer Name: ";
                        std::string name = getLineInput();
                        if (isOnlyLettersAndSpaces(name)) {
                            std::strncpy(customerName, name.c_str(), sizeof(customerName) - 1);
                            customerName[sizeof(customerName) - 1] = '\0';
                            std::cout << COLOR_GREEN << "Name updated successfully!" << COLOR_RESET << std::endl;
                            break;
                        }
                        std::cout << COLOR_RED << "Invalid name string." << COLOR_RESET << std::endl;
                    }
                    break;
                }
                case 2: {
                    while (true) {
                        std::cout << "Enter New Father's Name: ";
                        std::string name = getLineInput();
                        if (isOnlyLettersAndSpaces(name)) {
                            std::strncpy(fathersName, name.c_str(), sizeof(fathersName) - 1);
                            fathersName[sizeof(fathersName) - 1] = '\0';
                            std::cout << COLOR_GREEN << "Father's name updated successfully!" << COLOR_RESET << std::endl;
                            break;
                        }
                        std::cout << COLOR_RED << "Invalid name string." << COLOR_RESET << std::endl;
                    }
                    break;
                }
                case 3: {
                    while (true) {
                        std::cout << "Enter Gender (Male/Female/Other): ";
                        std::string gen = getLineInput();
                        std::string normGen = toUpperCase(gen);
                        if (normGen == "MALE" || normGen == "FEMALE" || normGen == "OTHER") {
                            std::string formattedGen = (normGen == "MALE") ? "Male" : (normGen == "FEMALE" ? "Female" : "Other");
                            std::strncpy(gender, formattedGen.c_str(), sizeof(gender) - 1);
                            gender[sizeof(gender) - 1] = '\0';
                            std::cout << COLOR_GREEN << "Gender updated successfully!" << COLOR_RESET << std::endl;
                            break;
                        }
                        std::cout << COLOR_RED << "Invalid Gender value." << COLOR_RESET << std::endl;
                    }
                    break;
                }
                case 4: {
                    while (true) {
                        std::cout << "Enter New Date of Birth (DD/MM/YYYY): ";
                        std::string birthDate = getLineInput();
                        if (isValidDate(birthDate)) {
                            std::strncpy(dob, birthDate.c_str(), sizeof(dob) - 1);
                            dob[sizeof(dob) - 1] = '\0';
                            std::cout << COLOR_GREEN << "DOB updated successfully!" << COLOR_RESET << std::endl;
                            break;
                        }
                        std::cout << COLOR_RED << "Invalid Date format." << COLOR_RESET << std::endl;
                    }
                    break;
                }
                case 5: {
                    while (true) {
                        std::cout << "Enter New Mobile Number (10 digits): ";
                        std::string mob = getLineInput();
                        if (isValidMobile(mob)) {
                            std::strncpy(mobileNumber, mob.c_str(), sizeof(mobileNumber) - 1);
                            mobileNumber[sizeof(mobileNumber) - 1] = '\0';
                            std::cout << COLOR_GREEN << "Mobile number updated successfully!" << COLOR_RESET << std::endl;
                            break;
                        }
                        std::cout << COLOR_RED << "Invalid Mobile number." << COLOR_RESET << std::endl;
                    }
                    break;
                }
                case 6: {
                    while (true) {
                        std::cout << "Enter New Email Address: ";
                        std::string em = getLineInput();
                        if (isValidEmail(em)) {
                            std::strncpy(email, em.c_str(), sizeof(email) - 1);
                            email[sizeof(email) - 1] = '\0';
                            std::cout << COLOR_GREEN << "Email updated successfully!" << COLOR_RESET << std::endl;
                            break;
                        }
                        std::cout << COLOR_RED << "Invalid Email format." << COLOR_RESET << std::endl;
                    }
                    break;
                }
                case 7: {
                    while (true) {
                        std::cout << "Enter New Address: ";
                        std::string addr = getLineInput();
                        if (!addr.empty()) {
                            std::strncpy(address, addr.c_str(), sizeof(address) - 1);
                            address[sizeof(address) - 1] = '\0';
                            std::cout << COLOR_GREEN << "Address updated successfully!" << COLOR_RESET << std::endl;
                            break;
                        }
                        std::cout << COLOR_RED << "Address cannot be empty." << COLOR_RESET << std::endl;
                    }
                    break;
                }
                case 8: {
                    while (true) {
                        std::cout << "Enter New Aadhaar Number (12 digits): ";
                        std::string aadh = getLineInput();
                        if (isValidAadhaar(aadh)) {
                            std::strncpy(aadhaarNumber, aadh.c_str(), sizeof(aadhaarNumber) - 1);
                            aadhaarNumber[sizeof(aadhaarNumber) - 1] = '\0';
                            std::cout << COLOR_GREEN << "Aadhaar number updated successfully!" << COLOR_RESET << std::endl;
                            break;
                        }
                        std::cout << COLOR_RED << "Invalid Aadhaar format." << COLOR_RESET << std::endl;
                    }
                    break;
                }
                case 9:
                    std::cout << COLOR_YELLOW << "Returning to main menu." << COLOR_RESET << std::endl;
                    break;
                default:
                    std::cout << COLOR_RED << "Invalid option choice." << COLOR_RESET << std::endl;
                    break;
            }
        } while (choice != 9);
    }

    /**
     * @brief Displays the account details in a clean card format.
     */
    void displayCard() const {
        std::cout << COLOR_CYAN << "\n==============================================" << COLOR_RESET << std::endl;
        std::cout << COLOR_WHITE << "            ACCOUNT DETAIL CARD" << COLOR_RESET << std::endl;
        std::cout << COLOR_CYAN << "==============================================" << COLOR_RESET << std::endl;
        std::cout << " Account Number   : " << COLOR_YELLOW << accountNumber << COLOR_RESET << std::endl;
        std::cout << " Account Holder   : " << customerName << std::endl;
        std::cout << " Father's Name    : " << fathersName << std::endl;
        std::cout << " Gender           : " << gender << std::endl;
        std::cout << " Date of Birth    : " << dob << std::endl;
        std::cout << " Mobile Number    : " << mobileNumber << std::endl;
        std::cout << " Email ID         : " << email << std::endl;
        std::cout << " Address          : " << address << std::endl;
        std::cout << " Aadhaar Number   : " << aadhaarNumber << std::endl;
        std::cout << " Account Type     : " << accountType << std::endl;
        std::cout << " Current Balance  : " << COLOR_GREEN << "₹" << std::fixed << std::setprecision(2) << balance << COLOR_RESET << std::endl;
        std::cout << COLOR_CYAN << "==============================================" << COLOR_RESET << std::endl;
    }

    /**
     * @brief Prints account info as a row in a tabular list.
     */
    void displayTableRow() const {
        std::cout << "| " << std::left << std::setw(14) << accountNumber
                  << "| " << std::setw(20) << customerName
                  << "| " << std::setw(9) << accountType
                  << "| " << std::right << std::setw(13) << std::fixed << std::setprecision(2) << balance
                  << " | " << std::left << std::setw(12) << mobileNumber
                  << " | " << std::setw(14) << aadhaarNumber << " |" << std::endl;
    }
};

// ==========================================
//          FILE OPERATIONS & MODULES
// ==========================================

/**
 * @brief Utility function to clear console screen.
 */
void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

/**
 * @brief Standard header styling.
 */
void displayHeader(const std::string& title) {
    clearScreen();
    std::cout << COLOR_BLUE << "==========================================================================" << COLOR_RESET << std::endl;
    std::cout << COLOR_WHITE << "                      " << title << COLOR_RESET << std::endl;
    std::cout << COLOR_BLUE << "==========================================================================" << COLOR_RESET << std::endl;
}

/**
 * @brief Utility to wait for user to press enter.
 */
void waitForEnter() {
    std::cout << "\nPress Enter to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

/**
 * @brief Checks if a given account number already exists in accounts.dat
 */
bool accountExists(long long accNum) {
    std::ifstream file(ACCOUNTS_FILE, std::ios::binary);
    if (!file) return false;

    BankAccount temp;
    while (file.read(reinterpret_cast<char*>(&temp), sizeof(BankAccount))) {
        if (temp.getAccountNumber() == accNum) {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

/**
 * @brief Create and save a new bank account.
 */
void createAccount() {
    displayHeader("CREATE NEW BANK ACCOUNT");
    
    long long accNum;
    while (true) {
        std::cout << "Enter Desired Account Number (Positive Integer): ";
        if (std::cin >> accNum) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (accNum <= 0) {
                std::cout << COLOR_RED << "Account number must be greater than zero." << COLOR_RESET << std::endl;
                continue;
            }
            if (accountExists(accNum)) {
                std::cout << COLOR_RED << "Account number already exists. Please choose a unique number." << COLOR_RESET << std::endl;
                continue;
            }
            break;
        } else {
            std::cout << COLOR_RED << "Invalid input. Please enter numbers only." << COLOR_RESET << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

    BankAccount account;
    account.inputDetails(accNum);

    // Save to binary file
    std::ofstream file(ACCOUNTS_FILE, std::ios::binary | std::ios::app);
    if (file) {
        file.write(reinterpret_cast<const char*>(&account), sizeof(BankAccount));
        file.close();
        std::cout << COLOR_GREEN << "\nAccount created successfully and saved to " << ACCOUNTS_FILE << "!" << COLOR_RESET << std::endl;

        // Log opening balance transaction
        long long txnId = getNextTransactionId();
        Transaction txn(account.getAccountNumber(), txnId, "DEPOSIT", account.getBalance(), account.getBalance());
        txn.saveToFile();
    } else {
        std::cerr << COLOR_RED << "Error: File could not be opened for writing. Record not saved." << COLOR_RESET << std::endl;
    }
    waitForEnter();
}

/**
 * @brief Displays all accounts stored in accounts.dat in tabular form.
 */
void displayAccounts() {
    displayHeader("ALL ACCOUNT RECORDS");

    std::ifstream file(ACCOUNTS_FILE, std::ios::binary);
    if (!file) {
        std::cout << COLOR_YELLOW << "No accounts registered or file accounts.dat is empty." << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }

    BankAccount temp;
    bool hasRecords = false;

    // Output Table Header
    std::cout << COLOR_CYAN << "+---------------+---------------------+----------+---------------+--------------+----------------+" << COLOR_RESET << std::endl;
    std::cout << COLOR_WHITE << "| Account No    | Customer Name       | Type     | Balance (INR) | Mobile No    | Aadhaar No     |" << COLOR_RESET << std::endl;
    std::cout << COLOR_CYAN << "+---------------+---------------------+----------+---------------+--------------+----------------+" << COLOR_RESET << std::endl;

    while (file.read(reinterpret_cast<char*>(&temp), sizeof(BankAccount))) {
        temp.displayTableRow();
        hasRecords = true;
    }
    std::cout << COLOR_CYAN << "+---------------+---------------------+----------+---------------+--------------+----------------+" << COLOR_RESET << std::endl;

    file.close();

    if (!hasRecords) {
        clearScreen();
        displayHeader("ALL ACCOUNT RECORDS");
        std::cout << COLOR_YELLOW << "No account records found in " << ACCOUNTS_FILE << "." << COLOR_RESET << std::endl;
    }
    waitForEnter();
}

/**
 * @brief Search for a specific account and print details.
 */
void searchAccount() {
    displayHeader("SEARCH ACCOUNT DETAILS");

    long long accNum;
    std::cout << "Enter Account Number to Search: ";
    if (!(std::cin >> accNum)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << COLOR_RED << "Invalid Account Number format." << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::ifstream file(ACCOUNTS_FILE, std::ios::binary);
    if (!file) {
        std::cout << COLOR_RED << "Error opening database file " << ACCOUNTS_FILE << "!" << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }

    BankAccount temp;
    bool found = false;
    while (file.read(reinterpret_cast<char*>(&temp), sizeof(BankAccount))) {
        if (temp.getAccountNumber() == accNum) {
            temp.displayCard();
            found = true;
            break;
        }
    }
    file.close();

    if (!found) {
        std::cout << COLOR_RED << "Account #" << accNum << " not found in system." << COLOR_RESET << std::endl;
    }
    waitForEnter();
}

/**
 * @brief Handles Deposit Money transaction.
 */
void depositMoney() {
    displayHeader("DEPOSIT MONEY");

    long long accNum;
    std::cout << "Enter Account Number: ";
    if (!(std::cin >> accNum)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << COLOR_RED << "Invalid input format." << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::ifstream checkFile(ACCOUNTS_FILE, std::ios::binary);
    if (!checkFile) {
        std::cout << COLOR_RED << "Database is empty or could not be accessed." << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }
    checkFile.close();

    double amt;
    std::cout << "Enter Amount to Deposit: ₹";
    if (!(std::cin >> amt)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << COLOR_RED << "Invalid amount format." << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (amt <= 0) {
        std::cout << COLOR_RED << "Deposit amount must be greater than zero." << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }

    // Read all records, modify the relevant one, and rewrite
    std::ifstream inFile(ACCOUNTS_FILE, std::ios::binary);
    std::vector<BankAccount> accounts;
    BankAccount temp;
    bool found = false;
    double newBalance = 0.0;

    while (inFile.read(reinterpret_cast<char*>(&temp), sizeof(BankAccount))) {
        if (temp.getAccountNumber() == accNum) {
            newBalance = temp.getBalance() + amt;
            temp.setBalance(newBalance);
            found = true;
        }
        accounts.push_back(temp);
    }
    inFile.close();

    if (!found) {
        std::cout << COLOR_RED << "Account #" << accNum << " not found!" << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }

    // Rewrite data file
    std::ofstream outFile(ACCOUNTS_FILE, std::ios::binary | std::ios::trunc);
    for (const auto& acc : accounts) {
        outFile.write(reinterpret_cast<const char*>(&acc), sizeof(BankAccount));
    }
    outFile.close();

    // Log the transaction
    long long txnId = getNextTransactionId();
    Transaction txn(accNum, txnId, "DEPOSIT", amt, newBalance);
    txn.saveToFile();

    std::cout << COLOR_GREEN << "Successfully deposited ₹" << std::fixed << std::setprecision(2) << amt 
              << " to Account #" << accNum << ". New Balance: ₹" << newBalance << COLOR_RESET << std::endl;
    waitForEnter();
}

/**
 * @brief Handles Withdraw Money transaction under minimum balance and limit rules.
 */
void withdrawMoney() {
    displayHeader("WITHDRAW MONEY");

    long long accNum;
    std::cout << "Enter Account Number: ";
    if (!(std::cin >> accNum)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << COLOR_RED << "Invalid input format." << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    double amt;
    std::cout << "Enter Amount to Withdraw: ₹";
    if (!(std::cin >> amt)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << COLOR_RED << "Invalid amount format." << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (amt <= 0) {
        std::cout << COLOR_RED << "Withdrawal amount must be greater than zero." << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }

    std::ifstream inFile(ACCOUNTS_FILE, std::ios::binary);
    if (!inFile) {
        std::cout << COLOR_RED << "Database is empty." << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }

    std::vector<BankAccount> accounts;
    BankAccount temp;
    bool found = false;
    bool validTransaction = false;
    double newBalance = 0.0;

    while (inFile.read(reinterpret_cast<char*>(&temp), sizeof(BankAccount))) {
        if (temp.getAccountNumber() == accNum) {
            found = true;
            double currentBal = temp.getBalance();
            std::string type = toUpperCase(temp.getAccountType());
            double minRequired = (type == "SAVINGS") ? MIN_BALANCE_SAVINGS : MIN_BALANCE_CURRENT;

            if (currentBal - amt < minRequired) {
                std::cout << COLOR_RED << "Transaction Rejected: Insufficient balance." << std::endl;
                std::cout << "Current Balance: ₹" << std::fixed << std::setprecision(2) << currentBal << std::endl;
                std::cout << "Required Minimum Balance: ₹" << minRequired << std::endl;
                std::cout << "Maximum withdrawable: ₹" << (currentBal - minRequired > 0 ? currentBal - minRequired : 0.0) << COLOR_RESET << std::endl;
            } else {
                newBalance = currentBal - amt;
                temp.setBalance(newBalance);
                validTransaction = true;
            }
        }
        accounts.push_back(temp);
    }
    inFile.close();

    if (!found) {
        std::cout << COLOR_RED << "Account #" << accNum << " not found!" << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }

    if (validTransaction) {
        // Rewrite data file
        std::ofstream outFile(ACCOUNTS_FILE, std::ios::binary | std::ios::trunc);
        for (const auto& acc : accounts) {
            outFile.write(reinterpret_cast<const char*>(&acc), sizeof(BankAccount));
        }
        outFile.close();

        // Log the transaction
        long long txnId = getNextTransactionId();
        Transaction txn(accNum, txnId, "WITHDRAWAL", amt, newBalance);
        txn.saveToFile();

        std::cout << COLOR_GREEN << "Successfully withdrew ₹" << std::fixed << std::setprecision(2) << amt 
                  << " from Account #" << accNum << ". Remaining Balance: ₹" << newBalance << COLOR_RESET << std::endl;
    }
    waitForEnter();
}

/**
 * @brief Handles transfer of funds between two accounts in one atomic database operation.
 */
void transferMoney() {
    displayHeader("TRANSFER FUNDS");

    long long srcAccNum, destAccNum;
    std::cout << "Enter Sender Account Number: ";
    if (!(std::cin >> srcAccNum)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << COLOR_RED << "Invalid sender account number." << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Enter Receiver Account Number: ";
    if (!(std::cin >> destAccNum)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << COLOR_RED << "Invalid receiver account number." << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (srcAccNum == destAccNum) {
        std::cout << COLOR_RED << "Sender and Receiver account numbers cannot be the same." << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }

    double amt;
    std::cout << "Enter Amount to Transfer: ₹";
    if (!(std::cin >> amt)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << COLOR_RED << "Invalid transfer amount." << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (amt <= 0) {
        std::cout << COLOR_RED << "Transfer amount must be greater than zero." << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }

    std::ifstream inFile(ACCOUNTS_FILE, std::ios::binary);
    if (!inFile) {
        std::cout << COLOR_RED << "No accounts registered in database." << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }

    std::vector<BankAccount> accounts;
    BankAccount temp;
    int srcIndex = -1, destIndex = -1;
    int curIndex = 0;

    // Load to memory and resolve indexes
    while (inFile.read(reinterpret_cast<char*>(&temp), sizeof(BankAccount))) {
        if (temp.getAccountNumber() == srcAccNum) srcIndex = curIndex;
        if (temp.getAccountNumber() == destAccNum) destIndex = curIndex;
        accounts.push_back(temp);
        curIndex++;
    }
    inFile.close();

    if (srcIndex == -1) {
        std::cout << COLOR_RED << "Sender Account #" << srcAccNum << " not found!" << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }
    if (destIndex == -1) {
        std::cout << COLOR_RED << "Receiver Account #" << destAccNum << " not found!" << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }

    BankAccount& srcAcc = accounts[srcIndex];
    BankAccount& destAcc = accounts[destIndex];

    double srcMinRequired = (toUpperCase(srcAcc.getAccountType()) == "SAVINGS") ? MIN_BALANCE_SAVINGS : MIN_BALANCE_CURRENT;

    if (srcAcc.getBalance() - amt < srcMinRequired) {
        std::cout << COLOR_RED << "Transfer Rejected: Insufficient balance in Sender Account." << std::endl;
        std::cout << "Sender Current Balance: ₹" << std::fixed << std::setprecision(2) << srcAcc.getBalance() << std::endl;
        std::cout << "Required Minimum Balance: ₹" << srcMinRequired << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }

    // Perform atomic transaction updates in memory vector
    srcAcc.setBalance(srcAcc.getBalance() - amt);
    destAcc.setBalance(destAcc.getBalance() + amt);

    // Save modifications back to file
    std::ofstream outFile(ACCOUNTS_FILE, std::ios::binary | std::ios::trunc);
    for (const auto& acc : accounts) {
        outFile.write(reinterpret_cast<const char*>(&acc), sizeof(BankAccount));
    }
    outFile.close();

    // Log transaction details for both parties
    long long txnIdSender = getNextTransactionId();
    Transaction txnSender(srcAccNum, txnIdSender, "TRANSFER TO", amt, srcAcc.getBalance(), destAccNum);
    txnSender.saveToFile();

    long long txnIdReceiver = getNextTransactionId();
    Transaction txnReceiver(destAccNum, txnIdReceiver, "TRANSFER FROM", amt, destAcc.getBalance(), srcAccNum);
    txnReceiver.saveToFile();

    std::cout << COLOR_GREEN << "Successfully transferred ₹" << std::fixed << std::setprecision(2) << amt 
              << " from #" << srcAccNum << " to #" << destAccNum << "." << COLOR_RESET << std::endl;
    std::cout << "Sender's remaining balance: ₹" << srcAcc.getBalance() << std::endl;
    waitForEnter();
}

/**
 * @brief Checks and displays the current balance of an account.
 */
void checkBalance() {
    displayHeader("CHECK BALANCE");

    long long accNum;
    std::cout << "Enter Account Number: ";
    if (!(std::cin >> accNum)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << COLOR_RED << "Invalid format." << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::ifstream file(ACCOUNTS_FILE, std::ios::binary);
    if (!file) {
        std::cout << COLOR_RED << "No accounts registered in database." << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }

    BankAccount temp;
    bool found = false;
    while (file.read(reinterpret_cast<char*>(&temp), sizeof(BankAccount))) {
        if (temp.getAccountNumber() == accNum) {
            std::cout << "\nAccount Holder : " << COLOR_WHITE << temp.getCustomerName() << COLOR_RESET << std::endl;
            std::cout << "Account Type   : " << temp.getAccountType() << std::endl;
            std::cout << "Current Balance: " << COLOR_GREEN << "₹" << std::fixed << std::setprecision(2) << temp.getBalance() << COLOR_RESET << std::endl;
            found = true;
            break;
        }
    }
    file.close();

    if (!found) {
        std::cout << COLOR_RED << "Account #" << accNum << " not found!" << COLOR_RESET << std::endl;
    }
    waitForEnter();
}

/**
 * @brief Update customer details via update menu.
 */
void updateAccount() {
    displayHeader("UPDATE CUSTOMER DETAILS");

    long long accNum;
    std::cout << "Enter Account Number to Update: ";
    if (!(std::cin >> accNum)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << COLOR_RED << "Invalid Account Number format." << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::ifstream inFile(ACCOUNTS_FILE, std::ios::binary);
    if (!inFile) {
        std::cout << COLOR_RED << "No accounts registered in database." << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }

    std::vector<BankAccount> accounts;
    BankAccount temp;
    bool found = false;

    while (inFile.read(reinterpret_cast<char*>(&temp), sizeof(BankAccount))) {
        if (temp.getAccountNumber() == accNum) {
            found = true;
            // Launch the sub-menu for details updating
            temp.updateDetails();
        }
        accounts.push_back(temp);
    }
    inFile.close();

    if (!found) {
        std::cout << COLOR_RED << "Account #" << accNum << " not found!" << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }

    // Write modified records back to accounts.dat
    std::ofstream outFile(ACCOUNTS_FILE, std::ios::binary | std::ios::trunc);
    for (const auto& acc : accounts) {
        outFile.write(reinterpret_cast<const char*>(&acc), sizeof(BankAccount));
    }
    outFile.close();

    std::cout << COLOR_GREEN << "Account updates written successfully to database." << COLOR_RESET << std::endl;
    waitForEnter();
}

/**
 * @brief Delete an existing account from the system.
 */
void deleteAccount() {
    displayHeader("DELETE ACCOUNT RECORD");

    long long accNum;
    std::cout << "Enter Account Number to Delete: ";
    if (!(std::cin >> accNum)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << COLOR_RED << "Invalid Account Number format." << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::ifstream inFile(ACCOUNTS_FILE, std::ios::binary);
    if (!inFile) {
        std::cout << COLOR_RED << "No accounts found in database." << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }

    std::vector<BankAccount> accounts;
    BankAccount temp;
    bool found = false;

    while (inFile.read(reinterpret_cast<char*>(&temp), sizeof(BankAccount))) {
        if (temp.getAccountNumber() == accNum) {
            found = true;
            std::cout << COLOR_YELLOW << "Account found: " << temp.getCustomerName() 
                      << " with balance ₹" << temp.getBalance() << COLOR_RESET << std::endl;
            std::cout << COLOR_RED << "Are you sure you want to permanently delete this account? (Y/N): " << COLOR_RESET;
            std::string confirm = getLineInput();
            std::string confirmUpper = toUpperCase(confirm);
            if (confirmUpper != "Y" && confirmUpper != "YES") {
                std::cout << COLOR_YELLOW << "Deletion cancelled." << COLOR_RESET << std::endl;
                accounts.push_back(temp);
                found = false; // Prevents writing deleted status message
            }
            continue; // Skip appending this to accounts vector to delete it
        }
        accounts.push_back(temp);
    }
    inFile.close();

    if (!found) {
        if (!accountExists(accNum)) {
            std::cout << COLOR_RED << "Account #" << accNum << " does not exist." << COLOR_RESET << std::endl;
        }
        waitForEnter();
        return;
    }

    // Write back files (truncating original)
    std::ofstream outFile(ACCOUNTS_FILE, std::ios::binary | std::ios::trunc);
    for (const auto& acc : accounts) {
        outFile.write(reinterpret_cast<const char*>(&acc), sizeof(BankAccount));
    }
    outFile.close();

    std::cout << COLOR_GREEN << "Account #" << accNum << " successfully deleted." << COLOR_RESET << std::endl;
    waitForEnter();
}

/**
 * @brief Displays transaction history, with search options for a specific account or showing all.
 */
void transactionHistory() {
    displayHeader("TRANSACTION HISTORY LOGS");

    std::ifstream file(TRANSACTIONS_FILE, std::ios::binary);
    if (!file) {
        std::cout << COLOR_YELLOW << "No transaction records found in " << TRANSACTIONS_FILE << "." << COLOR_RESET << std::endl;
        waitForEnter();
        return;
    }

    std::cout << "1. View All Transactions" << std::endl;
    std::cout << "2. Filter Transactions by Account Number" << std::endl;
    std::cout << "Select Output Option: ";
    int option;
    if (!(std::cin >> option)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << COLOR_RED << "Invalid option." << COLOR_RESET << std::endl;
        file.close();
        waitForEnter();
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    long long searchAccNum = -1;
    if (option == 2) {
        std::cout << "Enter Account Number to filter logs: ";
        if (!(std::cin >> searchAccNum)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << COLOR_RED << "Invalid account number." << COLOR_RESET << std::endl;
            file.close();
            waitForEnter();
            return;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    } else if (option != 1) {
        std::cout << COLOR_RED << "Invalid Choice." << COLOR_RESET << std::endl;
        file.close();
        waitForEnter();
        return;
    }

    Transaction txn;
    bool hasRecords = false;

    displayHeader(option == 1 ? "ALL TRANSACTION LOGS" : "TRANSACTION LOGS FOR ACCOUNT #" + std::to_string(searchAccNum));

    // Render Table Header
    std::cout << COLOR_CYAN << "+-------------+----------------------+-----------------+--------------+----------------+-----------------+" << COLOR_RESET << std::endl;
    std::cout << COLOR_WHITE << "| TXN ID      | Timestamp            | Type            | Amount (INR) | Balance After  | Related Account |" << COLOR_RESET << std::endl;
    std::cout << COLOR_CYAN << "+-------------+----------------------+-----------------+--------------+----------------+-----------------+" << COLOR_RESET << std::endl;

    while (file.read(reinterpret_cast<char*>(&txn), sizeof(Transaction))) {
        if (option == 1 || txn.getAccountNumber() == searchAccNum) {
            txn.displayRow();
            hasRecords = true;
        }
    }
    std::cout << COLOR_CYAN << "+-------------+----------------------+-----------------+--------------+----------------+-----------------+" << COLOR_RESET << std::endl;

    file.close();

    if (!hasRecords) {
        clearScreen();
        displayHeader("TRANSACTION HISTORY LOGS");
        std::cout << COLOR_YELLOW << "No transaction records found matching search filters." << COLOR_RESET << std::endl;
    }
    waitForEnter();
}

// ==========================================
//              MAIN MENU LOOP
// ==========================================
int main() {
    int choice = 0;
    while (true) {
        clearScreen();
        std::cout << COLOR_BLUE << "==========================================================================" << COLOR_RESET << std::endl;
        std::cout << COLOR_WHITE << "               APEX BANKING CORPORATION - MANAGEMENT SYSTEM" << COLOR_RESET << std::endl;
        std::cout << COLOR_BLUE << "==========================================================================" << COLOR_RESET << std::endl;
        std::cout << " 1. " << COLOR_CYAN << "Create New Account" << COLOR_RESET << std::endl;
        std::cout << " 2. Display All Accounts" << std::endl;
        std::cout << " 3. Search Account Details" << std::endl;
        std::cout << " 4. Deposit Money" << std::endl;
        std::cout << " 5. Withdraw Money" << std::endl;
        std::cout << " 6. Transfer Money Between Accounts" << std::endl;
        std::cout << " 7. Check Account Balance" << std::endl;
        std::cout << " 8. Update Customer Details" << std::endl;
        std::cout << " 9. Delete Bank Account" << std::endl;
        std::cout << " 10. View Transaction History" << std::endl;
        std::cout << " 11. " << COLOR_RED << "Exit Application" << COLOR_RESET << std::endl;
        std::cout << COLOR_BLUE << "--------------------------------------------------------------------------" << COLOR_RESET << std::endl;
        std::cout << "Enter your choice (1-11): ";

        if (!(std::cin >> choice)) {
            std::cin.clear(); // Clear error stream state
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << COLOR_RED << "\nInvalid Selection! Please enter a number." << COLOR_RESET << std::endl;
            waitForEnter();
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2:
                displayAccounts();
                break;
            case 3:
                searchAccount();
                break;
            case 4:
                depositMoney();
                break;
            case 5:
                withdrawMoney();
                break;
            case 6:
                transferMoney();
                break;
            case 7:
                checkBalance();
                break;
            case 8:
                updateAccount();
                break;
            case 9:
                deleteAccount();
                break;
            case 10:
                transactionHistory();
                break;
            case 11:
                std::cout << COLOR_YELLOW << "\nThank you for choosing Apex Banking Corporation. Exiting..." << COLOR_RESET << std::endl;
                return 0;
            default:
                std::cout << COLOR_RED << "\nInvalid Option choice! Select numbers between 1 and 11." << COLOR_RESET << std::endl;
                waitForEnter();
                break;
        }
    }
    return 0;
}
