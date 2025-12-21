# 🏦 Bank Management System

> A comprehensive console-based banking application developed in C++ for managing client accounts, transactions, and financial operations with persistent file storage.

## 📖 Overview

This project is a **fully-featured banking management system** that provides a robust solution for managing client data, performing financial transactions, and maintaining account records. Built with modern C++ practices, it demonstrates proficiency in file handling, data structures, and modular programming.

The application offers an intuitive menu-driven interface for bank administrators to perform essential banking operations including client management (CRUD operations) and financial transactions (deposits, withdrawals, balance inquiries).

---

## ✨ Key Features

### 👥 Client Management
- **Add New Clients**: Register new clients with unique account numbers, PIN codes, names, phone numbers, and initial balances
- **View All Clients**: Display a formatted list of all registered clients with their complete information
- **Search Clients**: Quick lookup functionality by account number
- **Update Client Information**: Modify client details while preserving account integrity
- **Delete Clients**: Safely remove client accounts with confirmation prompts

### 💰 Transaction Management
- **Deposit Funds**: Add money to client accounts with validation and confirmation
- **Withdraw Funds**: Process withdrawals with balance verification to prevent overdrafts
- **Total Balance Report**: View comprehensive balance information for all clients with aggregate totals
- **Transaction Safety**: All operations include confirmation prompts to prevent accidental modifications

### 💾 Data Persistence
- **File-based Storage**: Client data is persistently stored in structured text files
- **Automatic Synchronization**: Changes are immediately saved to ensure data integrity
- **Custom Delimiter System**: Efficient parsing using custom delimiters (`#//#`)
- **Data Recovery**: Application loads existing client data on startup

---

## 🛠️ Technical Highlights

- **Language**: C++ (C++11 or later)
- **Data Structures**: STL `vector` for dynamic client management
- **File I/O**: `fstream` for persistent data storage and retrieval
- **Modular Design**: Well-organized functions with clear separation of concerns
- **Input Validation**: Duplicate account number prevention and balance sufficiency checks
- **User Experience**: Clear console interface with formatted output using `iomanip`
  
---

## 📂 Project Structure
```
bank-management-system/
│
├── main.cpp              # Main application source code
├── Malik.txt             # Client data storage file (auto-generated)
└── README.md             # Project documentation
```

---

## 🎯 Usage

Upon launching the application, you'll be presented with the **Main Menu**:
```
===================================================================
                    Main Menu Screen
===================================================================
     [1]  Show Clients List.
     [2]  Add New Client.
     [3]  Delete Client.
     [4]  Update Client Info.
     [5]  Find Client.
     [6]  Transactions.
     [7]  Exit.
===================================================================
```

### Example Workflow

1. **Add a new client** (Option 2)
2. **View all clients** (Option 1) to verify the addition
3. **Access Transactions menu** (Option 6)
4. **Make a deposit** or **withdrawal** (Options 1-2)
5. **View total balances** (Option 3) to see financial overview

---

## 🔒 Security Features

- PIN code protection for each account
- Confirmation prompts for critical operations (delete, transactions)
- Duplicate account number prevention
- Balance verification before withdrawals

---

## 🧩 Code Architecture

### Core Components

| Component | Description |
|-----------|-------------|
| **Data Structures** | `stClientData` struct for client information storage |
| **File Operations** | Reading/writing client data with delimiter-based parsing |
| **Menu System** | Enum-based menu navigation with switch-case handling |
| **Validation Functions** | Input validation and business logic enforcement |
| **Transaction Engine** | Deposit/withdraw operations with safety checks |

---

## 🎓 Learning Outcomes

This project demonstrates:
- ✅ **File I/O Operations**: Reading from and writing to text files
- ✅ **Data Structure Management**: Using vectors for dynamic data storage
- ✅ **String Manipulation**: Parsing and formatting structured data
- ✅ **Modular Programming**: Breaking down complex systems into manageable functions
- ✅ **User Interface Design**: Creating intuitive console-based menus
- ✅ **Error Handling**: Implementing validation and safety checks

---

## 🔮 Future Enhancements

- [ ] Implement user authentication system for admin access
- [ ] Add transaction history logging
- [ ] Support for multiple currencies
- [ ] Database integration (MySQL/SQLite)
- [ ] Transfer functionality between accounts
- [ ] Interest calculation for savings accounts
- [ ] Export reports to CSV/PDF








---

*Developed as part of professional training in application development*
