# Bank Management System (C++)

A comprehensive, production-quality, and beginner-friendly console-based **Bank Management System** developed in C++17. The application employs Object-Oriented Programming (OOP) principles, robust file handling for persistent data storage, strict input validation, and formatting for a clean user interface.

This system is fully compatible and compiles without errors in modern C++ environments including **Code::Blocks**, **Dev-C++**, **Visual Studio Code (g++)**, and **MinGW**.

---

## 🌟 Features & Modules

The system provides a menu-driven console interface with the following modules:

1. **Create New Account**: Setup savings or current accounts with unique account numbers.
2. **Display All Accounts**: Print all registered accounts in a professionally styled table.
3. **Search Account**: Instantly lookup comprehensive details for any account by number.
4. **Deposit Money**: Credit money to an account (updates balances and logs transactions).
5. **Withdraw Money**: Debit money from an account (validates minimum balance constraints).
6. **Transfer Money**: Shift funds between sender and receiver in an atomic transaction.
7. **Check Balance**: Quick check of account balances.
8. **Update Details**: Sub-menu to update selective customer details (name, DOB, mobile, address, etc.).
9. **Delete Account**: Close accounts permanently and delete them from files.
10. **Transaction History**: View all transactions or filter transaction logs by a specific account number.
11. **Exit Application**: Exit securely.

---

## 🔒 Banking Rules & Constraints

- **Unique Accounts**: The system prevents creating duplicate account numbers.
- **Deposit Limit**: Deposit amounts must be greater than zero.
- **Minimum Balance**:
  - **Savings Account**: Minimum balance of **₹500** must be maintained at all times.
  - **Current Account**: Minimum balance of **₹1000** must be maintained at all times.
- **Withdrawal / Transfer Checks**: Transactions are rejected if the account balance falls below the required minimum.
- **Strict Data Validation**:
  - **Name/Father's Name**: Alphabetic characters and spaces only.
  - **Gender**: Must be Male, Female, or Other.
  - **Date of Birth**: Checked for valid `DD/MM/YYYY` format and calendar constraints (including leap years).
  - **Mobile Number**: Must be exactly a 10-digit number.
  - **Email**: Must contain `@` and `.` in logical sequence.
  - **Aadhaar Number**: Must be exactly a 12-digit number.

---

## 📂 File Handling Design

Data is saved in binary files to prevent corruption and allow structured read/write operations:
- **`accounts.dat`**: Stores the binary records of all `BankAccount` objects.
- **`transactions.dat`**: Stores the sequential logs of all `Transaction` objects (credits, debits, transfers).

For reliability and compiler compatibility, the program uses fixed-size character arrays (`char[]`) instead of dynamic types (`std::string`) inside written structures, preventing pointer serialization issues.

---

## 🛠️ Compilation & Execution Instructions

### 1. Visual Studio Code (g++)
1. Open the directory in VS Code.
2. Ensure you have the C/C++ extension installed.
3. Run the following compile command in the VS Code terminal:
   ```bash
   g++ -std=c++17 main.cpp -o bank_system.exe
   ```
4. Run the executable:
   ```bash
   ./bank_system.exe
   ```

### 2. Dev-C++
1. Open Dev-C++.
2. Go to **File -> Open Project or File** and select `main.cpp`.
3. Go to **Tools -> Compiler Options**. Make sure the compiler configured is 64-bit Release (or standard MinGW) and has support for `-std=c++17` enabled.
4. Press **F11** (Compile & Run) to compile and execute the system.

### 3. Code::Blocks
1. Open Code::Blocks.
2. Go to **File -> Open...** and select `main.cpp`.
3. Go to **Settings -> Compiler...** and check the box that says `"Have G++ follow the C++17 ISO C++ language standard [-std=c++17]"`.
4. Press **F9** (Build and Run) to run the application.

### 4. MinGW (Command Line)
1. Open PowerShell or Command Prompt.
2. Navigate to the project directory.
3. Execute:
   ```cmd
   g++ -std=c++17 main.cpp -o bank_system.exe
   ```
4. Run:
   ```cmd
   bank_system.exe
   ```

---

## 📐 Architecture & Classes

The application is structured around two primary classes:

### 1. Class: `BankAccount`
- **Private Properties**:
  - `accountNumber` (long long)
  - `customerName` (char[50])
  - `fathersName` (char[50])
  - `gender` (char[10])
  - `dob` (char[15])
  - `mobileNumber` (char[15])
  - `email` (char[50])
  - `address` (char[100])
  - `aadhaarNumber` (char[16])
  - `accountType` (char[10])
  - `balance` (double)
- **Key Methods**:
  - `inputDetails(long long)`: Captures customer details with checks.
  - `displayCard()`: Prints details card.
  - `displayTableRow()`: Formats details into an ASCII table row.
  - `updateDetails()`: Hosts sub-menu for updating fields.

### 2. Class: `Transaction`
- **Private Properties**:
  - `accountNumber` (long long)
  - `transactionId` (long long)
  - `dateTime` (char[30])
  - `type` (char[20])
  - `amount` (double)
  - `balanceAfter` (double)
  - `targetAccount` (long long)
- **Key Methods**:
  - `saveToFile()`: Appends binary record to `transactions.dat`.
  - `displayRow()`: Prints transaction details in tabular layout.

---

## 🏛️ Class Diagram (ASCII Representation)

```text
+------------------------------------------+       +------------------------------------------+
|               BankAccount                |       |               Transaction                |
+------------------------------------------+       +------------------------------------------+
| - accountNumber   : long long            |       | - accountNumber   : long long            |
| - customerName    : char[50]             |       | - transactionId   : long long            |
| - fathersName     : char[50]             |       | - dateTime        : char[30]             |
| - gender          : char[10]             |       | - type            : char[20]             |
| - dob             : char[15]             |       | - amount          : double               |
| - mobileNumber    : char[15]             |       | - balanceAfter    : double               |
| - email           : char[50]             |       | - targetAccount   : long long            |
| - address         : char[100]            |       +------------------------------------------+
| - aadhaarNumber   : char[16]             |       | + Transaction()                          |
| - accountType     : char[10]             |       | + Transaction(acc, txnId, type, ...)     |
| - balance         : double               |       | + getAccountNumber() : long long         |
| + BankAccount()                          |       | + saveToFile() : void                    |
| + inputDetails(long long accNum) : void  |       | + displayRow() : void                    |
| + displayCard() : void                   |       +------------------------------------------+
| + displayTableRow() : void               |
| + updateDetails() : void                 |
| + getAccountNumber() : long long         |
| + getBalance() : double                  |
| + setBalance(double bal) : void          |
+------------------------------------------+
```

For a comprehensive report, algorithms, flowcharts, test cases, and viva question sheets, please refer to the [PROJECT_REPORT.md](PROJECT_REPORT.md) file.
