# PROJECT REPORT: BANK MANAGEMENT SYSTEM IN C++

---

## 📑 TABLE OF CONTENTS
1. **Introduction**
2. **Objectives of the System**
3. **Core Features & System Constraints**
4. **System Architecture & Design**
   - Class Structure
   - ASCII Class Diagram
   - ASCII System Flowchart
5. **Algorithms & Detailed Module Flows**
6. **Sample Inputs and Outputs**
7. **Comprehensive Test Cases**
8. **Viva Questions and Answers (20+)**
9. **Conclusion & Future Scope**

---

## 1. INTRODUCTION

The **Bank Management System** is a console-based software application written in standard C++17. In the modern era, banking operations need to be secure, fast, and digitally organized. This application is designed to automate vital banking tasks like creating user profiles, retrieving profiles, tracking transactions, accepting deposits, validating withdrawals, transferring funds between accounts, updating profile details, and closing accounts. 

The software leverages **Object-Oriented Programming (OOP)** paradigms such as encapsulation, data structures, and parameterized constructors, coupled with **Binary File Handling** to ensure all records persist safely in external storage files (`accounts.dat` and `transactions.dat`). This keeps the bank's records available across multiple application lifecycles.

---

## 2. OBJECTIVES OF THE SYSTEM

- **Data Persistence**: Store banking logs and customer record sets inside binary files so that details are retained after software termination.
- **Strict Financial Integrity**: Enforce transaction constraints (e.g. preventing negative transactions and checking required minimum balances).
- **OOP Implementation**: Demonstrate clean code design using encapsulated class structures, private variables, public getters/setters, default constructors, and helper functions.
- **Robust Exception and Input Validation**: Prevent system crashes by verifying numerical bounds, format specifications (Aadhaar, Mobile, Email, Dates), and invalid keyboard entries.
- **Human-Readable Output Formatting**: Render transaction and account tables clearly using standard streams and manipulator flags.

---

## 3. CORE FEATURES & SYSTEM CONSTRAINTS

### Core Features:
1. **Interactive Menu Shell**: Menu loops until explicit exit selection.
2. **Transactional Logging**: Automatic generation of date-stamped transaction logs.
3. **Fund Transfers**: Direct peer-to-peer balance transfer updating both sender and receiver files.
4. **Customer Profiling**: Handles name, father's name, gender, date of birth, contact details, address, Aadhaar number, account type, and balance.

### Critical Constraints:
- **No Duplicate IDs**: The system scans existing data directories and rejects duplicate account numbers.
- **Minimum Balance Limits**:
  - Savings: **₹500**
  - Current: **₹1000**
- **Numeric Validation**: Standard input stream checks protect inputs from entering infinite failure loops.

---

## 4. SYSTEM ARCHITECTURE & DESIGN

### ASCII Class Diagram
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

### ASCII System Flowchart
```text
                     +----------------------------+
                     |        Start Program       |
                     +--------------+-------------+
                                    |
                                    v
                     +--------------+-------------+
                     |    Display Console Menu    |
                     +--------------+-------------+
                                    |
                                    v
                     +--------------+-------------+
                     |     Read User Selection    |
                     +--------------+-------------+
                                    |
        +-------+-------+-----+-----+-----+-----+-----+-------+--------+
        |       |       |     |     |     |     |     |       |        |
       (1)     (2)     (3)   (4)   (5)   (6)   (7)   (8)     (9)      (10)
        |       |       |     |     |     |     |     |       |        |
        v       v       v     v     v     v     v     v       v        v
     Create  Display  Search Dep.  With. Transfer Bal. Update  Delete  History
      Acc.    All     Acc.   Mon.  Mon.   Funds  Chk. Details   Acc.     Logs
        |       |       |     |     |     |     |     |       |        |
        +-------+-------+-----+-----+-----+-----+-----+-------+--------+
                                    |
                                    v
                     +--------------+-------------+
                     |    Process & Save to File  |
                     +--------------+-------------+
                                    |
                                    v
                     +--------------+-------------+
                     |   Prompt "Press Enter..."  |
                     +--------------+-------------+
                                    |
                                    +--- (Loops back to Menu)
```

---

## 5. ALGORITHMS & DETAILED MODULE FLOWS

### A. Algorithm: Create New Account (`createAccount()`)
1. **Input**: Desired unique account number.
2. **Duplicate Check**: Scan file `accounts.dat`. If account number is found, display error and prompt for another.
3. **Data Input**: Prompt user for name, father's name, gender, DOB, mobile number, email, address, Aadhaar, and account type.
4. **Validation**: Validate each field. If invalid, prompt again.
5. **Initial Deposit**: Check minimum balance requirement based on account type.
6. **Write**: Save binary data to file. Log initial deposit transaction.

### B. Algorithm: Withdraw Money (`withdrawMoney()`)
1. **Input**: Account number.
2. **Verification**: Scan `accounts.dat`. If not found, display error.
3. **Amount Entry**: Prompt for amount. Must be positive.
4. **Balance Check**: 
   - `MinRequired` = ₹500 (Savings) or ₹1000 (Current).
   - If `Balance - Amount < MinRequired`, reject transaction with error.
5. **Write Back**: Update balance field, write to file, and log transaction.

### C. Algorithm: Transfer Money (`transferMoney()`)
1. **Input**: Sender and Receiver account numbers.
2. **Verification**: Ensure both accounts exist and are distinct.
3. **Amount Check**: Sender balance minus transfer amount must be greater than or equal to sender's minimum balance.
4. **Update**: Deduct balance from sender, add balance to receiver.
5. **Log**: Record two transactions in `transactions.dat`.

---

## 6. SAMPLE INPUTS AND OUTPUTS

### Scenario A: Creating Savings Account (Validation Fail & Success)
```text
==========================================================================
                      CREATE NEW BANK ACCOUNT
==========================================================================
Enter Desired Account Number (Positive Integer): 1001
Creating Account: #1001
Enter Customer Name: John Doe
Enter Father's Name: Richard Doe
Enter Gender (Male/Female/Other): Male
Enter Date of Birth (DD/MM/YYYY): 31/02/2000
Invalid Date. Use DD/MM/YYYY format with valid calendar limits.
Enter Date of Birth (DD/MM/YYYY): 15/08/2000
Enter 10-digit Mobile Number: 98765
Invalid Mobile Number. Enter exactly 10 digits.
Enter 10-digit Mobile Number: 9876543210
Enter Email Address: john@doe
Invalid Email Format. (e.g., customer@bank.com)
Enter Email Address: john@doe.com
Enter Address: 123 Baker Street, London
Enter 12-digit Aadhaar Number: 123456789012
Enter Account Type (Savings / Current): Savings
Enter Opening Balance (Min ₹500): ₹400
Opening Balance is below the minimum required amount of ₹500
Enter Opening Balance (Min ₹500): ₹2000

Account created successfully and saved to accounts.dat!

Press Enter to continue...
```

### Scenario B: Transfer Funds
```text
==========================================================================
                      TRANSFER FUNDS
==========================================================================
Enter Sender Account Number: 1001
Enter Receiver Account Number: 1002
Enter Amount to Transfer: ₹500

Successfully transferred ₹500.00 from #1001 to #1002.
Sender's remaining balance: ₹1500.00

Press Enter to continue...
```

---

## 7. COMPREHENSIVE TEST CASES

| Test ID | Module | Input Scenario | Expected Output / Behavior | Status |
| :--- | :--- | :--- | :--- | :--- |
| **TC01** | Account Creation | Unique Acc Num `101`, valid details, Savings, Opening Bal ₹600 | Success. Save record, log txn, display success message. | Pass |
| **TC02** | Account Creation | Acc Num `101` (Duplicate ID) | Error: "Account number already exists. Please choose a unique number." | Pass |
| **TC03** | Account Creation | Name `John123` (Contains digits) | Error: "Invalid Name. Name should only contain letters and spaces." | Pass |
| **TC04** | Account Creation | DOB `30/02/2004` (Leap year feb check) | Error: "Invalid Date. Use DD/MM/YYYY format with valid calendar limits." | Pass |
| **TC05** | Account Creation | Mobile `98765432` (Only 8 digits) | Error: "Invalid Mobile Number. Enter exactly 10 digits." | Pass |
| **TC06** | Account Creation | Opening Balance ₹400 for Savings | Error: "Opening Balance is below the minimum required amount of ₹500." | Pass |
| **TC07** | Deposit Money | Valid Acc `101`, amount ₹1000 | Balance updates to `₹1600`. Saves transaction log. | Pass |
| **TC08** | Withdraw Money | Acc `101`, current bal `₹1600`, withdraw ₹1300 (Savings) | Rejection: "Transaction Rejected: Insufficient balance." (Remaining bal must be >= ₹500). | Pass |
| **TC09** | Transfer Funds | Src `101` (bal ₹1600), Dest `102` (bal ₹1000), transfer ₹500 | Src balance = `₹1100`, Dest balance = `₹1500`. 2 transaction logs recorded. | Pass |
| **TC10** | Delete Account | Acc `101`, Confirm = "Yes" | Account successfully removed from accounts list. | Pass |

---

## 8. VIVA QUESTIONS AND ANSWERS (20+)

### Q1: What are the main benefits of using Object-Oriented Programming (OOP) in this project?
**Ans:** OOP enables modular design through encapsulation. Data members like balance, mobile numbers, and Aadhaar are kept private within the `BankAccount` class and modified only via validated public member functions, preserving logical integrity.

### Q2: Why did we use fixed-size character arrays (`char[]`) inside classes written to files instead of `std::string`?
**Ans:** `std::string` allocates characters dynamically on the heap and contains pointers internally. If we write a class containing `std::string` to a binary file, we write memory pointers rather than the actual text. Upon loading, those pointers are invalid, leading to segmentation faults. Fixed-size arrays keep class sizes static and safe for direct binary serialization.

### Q3: What is encapsulation and how is it used in the code?
**Ans:** Encapsulation is the practice of bundling data and functions that operate on that data inside a single unit (a class) while restricting direct external access. In our code, all customer records are `private`, and access is exposed only through public methods (e.g., `getAccountNumber()`, `getBalance()`, `deposit()`).

### Q4: How does standard binary file reading and writing differ from text file handling?
**Ans:** Binary files write the memory representation of data structures directly to disk using streams (`write` and `read` blocks of bytes), preserving exact memory structures. Text files convert numbers and formatting into character symbols (ASCII), which introduces performance conversion overhead.

### Q5: How do we prevent duplicate account numbers during creation?
**Ans:** We call a verification function `accountExists(long long)` before finalizing registration. This opens `accounts.dat` in read mode, scans all records sequentially, and returns `true` if it finds a match.

### Q6: How does the application handle invalid numerical choices in menus (like entering letters)?
**Ans:** When a non-numeric character is inputted to an integer stream, the stream enters a failure state. We handle this by checking `if (!(std::cin >> choice))`, resetting the stream flag with `std::cin.clear()`, and cleaning up the buffer using `std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n')`.

### Q7: Explain the logic of the `deleteAccount()` method.
**Ans:** We read all records from `accounts.dat`. If a record matches the input account number, we skip it; otherwise, we append it to a temporary vector. Then we write all elements of this vector back into `accounts.dat`, overwriting it and removing the target record.

### Q8: What does the stream flag `std::ios::trunc` do?
**Ans:** `std::ios::trunc` tells the file stream to discard any existing content in the file and reduce its size to zero bytes upon opening, allowing a fresh write.

### Q9: Why is `#define _CRT_SECURE_NO_WARNINGS` included at the top of the file?
**Ans:** Microsoft Visual Studio compiler issues compiler warnings/errors for standard C functions like `std::localtime` and `std::strcpy`, suggesting safer MSVC alternatives. Defining this macro disables these compiler warnings.

### Q10: How do we fetch current dates and times in standard C++?
**Ans:** We include `<ctime>`. We fetch system time using `std::time(nullptr)` which returns a epoch `time_t` timestamp. This is then converted to a human-readable local timezone structure using `std::localtime()`, and formatted using `std::strftime()`.

### Q11: Explain the purpose of `std::fixed` and `std::setprecision` from `<iomanip>`.
**Ans:** They format float/double numeric outputs. `std::fixed` enforces decimal notation instead of scientific notation, and `std::setprecision(2)` limits decimal digits to exactly two places, which is standard for currency.

### Q12: Why are standard validation modules like Aadhaar and Mobile numbers checked before save?
**Ans:** It maintains database cleanliness. Checking rules (e.g., exactly 12 digits for Aadhaar, 10 for mobile) ensures data is valid before being written to disk.

### Q13: What happens if `accounts.dat` is missing when the program runs?
**Ans:** The system handles it gracefully. `std::ifstream` will fail to open the file and return `false`, which our logic checks to output user-friendly warnings (like "No accounts registered or file is empty") instead of crashing.

### Q14: How are transfer operations kept robust?
**Ans:** They are processed atomically in memory before being committed to disk. If the sender's balance is insufficient, the transaction is rejected, ensuring balances remain consistent.

### Q15: What is the role of default constructors in binary file reading?
**Ans:** When reading binary structures (`file.read(reinterpret_cast<char*>(&temp), sizeof(BankAccount))`), the compiler needs to allocate an empty object in memory first. The default constructor initializes this object with safe default values.

### Q16: How do we validate date formats (e.g. preventing days over 31 or invalid leap year dates)?
**Ans:** We check formatting first (e.g., length, positions of `/`), extract string sections, and convert them to integers. We then check if the month is between 1 and 12, and use a lookup array to verify that the day is valid for that month. For February, we check leap-year conditions to allow up to 29 days.

### Q17: What does `reinterpret_cast<char*>` do in file streams?
**Ans:** Binary stream methods `read()` and `write()` expect a pointer of type `char*` (byte stream representation). `reinterpret_cast` casts a pointer of one data type (like `BankAccount*`) to another (like `char*`) at the compiler level.

### Q18: What is a parameterized constructor?
**Ans:** A constructor that accepts arguments to initialize member variables when creating an object. We use it in `Transaction` to quickly create timestamped logs with specific amounts.

### Q19: What is the difference between a class and a structure in C++?
**Ans:** In C++, the only difference is the default access specifier. Members of a structure are public by default, while members of a class are private by default.

### Q20: Can we use inheritance in this system? How?
**Ans:** Yes. If we expand the system, we can create a base `Account` class and derive specialized `SavingsAccount` and `CurrentAccount` classes from it to override behaviors like minimum balance checks.

### Q21: Why do we use `std::cin.ignore()` after reading numeric choices?
**Ans:** Reading numbers leaves a newline character `\n` in the input stream. Subsequent calls to `getline()` would read this newline immediately and skip input prompts. `std::cin.ignore()` clears it.

---

## 9. CONCLUSION & FUTURE SCOPE

### Conclusion
The **Bank Management System** provides a robust, menu-driven command-line interface for common banking operations. Encapsulation protects sensitive customer data, input validation maintains database cleanliness, and binary serialization ensures records persist across program runs.

### Future Scope
1. **Interactive GUIs**: Transition the console interface to a graphical user interface (GUI) using libraries like Qt or wxWidgets.
2. **Encrypted Storage**: Encrypt `accounts.dat` and `transactions.dat` to protect user balances and personal details.
3. **Database Integration**: Replace binary files with SQL databases (e.g. SQLite, PostgreSQL) to support concurrent access.
4. **Authentication**: Add password/PIN checks for customer and administrator access.
