# Banking Management System (C Console Application)

A modular, menu-driven C console application designed to simulate core retail banking operations. It manages multiple customer accounts dynamically in memory using structures, pointers, and dynamic memory allocation (`malloc` / `realloc`).

## Features

* **Dynamic Account Creation:** Stores customer records (`Account` struct) in a dynamically resizing array, preventing hardcoded user limits.
* **Transaction Processing:** Supports real-time deposits and withdrawals with input validation and overdraft protection.
* **Balance Inquiry & Directory:** Displays individual account details or a formatted summary table of all active accounts.
* **Simple Interest Computation:** Calculates projected simple interest ($\text{SI} = \frac{P \times R \times T}{100}$) exclusively for `Savings` accounts.
* **Safe Memory & Input Management:** Prevents buffer overflow and infinite loops on invalid inputs, and frees all heap-allocated memory upon exit.

## Course Outcomes & Concepts Covered (CO1–CO5)

| Concept | Implementation in Project |
| :--- | :--- |
| **Structures (`struct`)** | Models customer entities with `accountNumber`, `name`, `accountType`, and `balance`. |
| **Pointers & Dynamic Memory** | Uses `malloc()` for initial heap allocation, `realloc()` for dynamic resizing, and double pointers (`Account **`) to update array references across functions. |
| **Functions & Modularity** | Separates concerns into dedicated functions (`createAccount`, `depositMoney`, `withdrawMoney`, `calculateInterest`, etc.). |
| **Control Flow** | Uses a `do-while` loop and `switch-case` block for continuous interactive menu navigation. |
| **Problem Solving** | Enforces duplicate account number checks, negative value validation, and account-type restrictions. |

## Prerequisites

* A C compiler such as **GCC** (`gcc`), **Clang**, or **MinGW** (on Windows).

## Compilation & Execution

1. **Clone the repository:**
   ```bash
   git clone https://github.com/your-username/banking-management-system-c.git
   cd banking-management-system-c
   ```

2. **Compile the source code:**
   ```bash
   gcc -Wall -Wextra -std=c11 bank_management.c -o bank_management
   ```

3. **Run the application:**
   * **Linux / macOS:**
     ```bash
     ./bank_management
     ```
   * **Windows:**
     ```cmd
     bank_management.exe
     ```

## Usage Example

```text
=========================================
        BANKING MANAGEMENT SYSTEM        
=========================================
1. Create New Account
2. Deposit Money
3. Withdraw Money
4. Check Account Balance
5. Compute Simple Interest (Savings)
6. Display All Accounts
7. Exit
-----------------------------------------
Enter your choice (1-7): 1

--- Create New Account ---
Enter Account Number: 1001
Enter Account Holder Name: Aarav Sharma
Select Account Type (1 for Savings, 2 for Current): 1
Enter Initial Deposit Amount: 5000
Account created successfully for Aarav Sharma (Acc #1001).
```

## Future Enhancements

* Persist account records across sessions using binary or CSV file handling (`fopen`, `fread`, `fwrite`).
* Add PIN/password authentication for account access.
* Maintain a transaction history log per account.
