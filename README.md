# Banque Misr ATM System

A comprehensive Console-based ATM Management System written in C. This project simulates a real-world ATM environment, featuring robust user authentication, persistent file storage for balances, and an integrated Admin Panel.

## 🚀 Features

- **Multi-User Authentication**: Users log in securely using their Account ID and PIN.
- **File Persistence**: All user data (balances, status) and transactions are saved securely to text databases (`users.txt` and `transactions.txt`). Balances are not lost when the program closes.
- **Account Locking Security**: An account is automatically locked after 3 incorrect PIN attempts.
- **Mini Statement**: View a log of your last 5 transactions (Deposits, Withdrawals, Transfers).
- **Admin Panel**: A dedicated administrative dashboard to view all active and blocked users, and to unblock accounts.
- **Cash Operations**: Supports basic operations including Deposits, Withdrawals (with validation for specific denominations like 5, 10, 20, 50, etc.), and P2P Transfers.

## 🛠️ Compilation & Execution

To compile and run this project, you need a standard C compiler (like GCC).

### Compile
```bash
gcc ATM.c -o ATM.exe
```

### Run
```bash
./ATM.exe
```

## 🔐 Default Credentials

Upon running the program for the first time, `users.txt` is pre-populated with some default accounts. 

**Admin Account:**
- **ID**: `0000`
- **PIN**: `(Any PIN)`

**Sample User Accounts:**
- **Ahmed**: ID `1234` | PIN `1234`
- **Kareem**: ID `2222` | PIN `1234`
- **Mohamed**: ID `4321` | PIN `1234`

## 📂 File Structure

- `ATM.c`: The core application source code.
- `users.txt`: Database for storing User IDs, PINs, Status, Balance, and Names.
- `transactions.txt`: Log file for storing timestamps and details of all operations.
