# 🏪 Inventory Management System — C++

A fully functional **console-based Inventory Management System** built in C++ that simulates real-world retail and warehouse operations. Features secure authentication, complete product CRUD, real-time stock management, transaction logging, and an automatic low stock alert system — all without a database.

---

## 📋 Table of Contents

- [Features](#-features)
- [Demo](#-demo)
- [Project Structure](#-project-structure)
- [Concepts Used](#-concepts-used)
- [How to Run](#-how-to-run)
- [File Storage Structure](#-file-storage-structure)
- [Functions Overview](#-functions-overview)
- [What I Learned](#-what-i-learned)
- [Future Improvements](#-future-improvements)
- [Author](#-author)

---

## ✅ Features

### 🔐 Authentication
- User **Registration** with duplicate username prevention
- Secure **Login** with credential verification
- Session management with **Logout**

### 📦 Product Management (Full CRUD)
- ➕ **Add Product** — ID, Name, Quantity, Price with duplicate ID check
- 👁️ **View Products** — formatted list with automatic Low Stock Warning
- 🔍 **Search Product** — find by Product ID
- ✏️ **Update Product** — selective field update (Name / Quantity / Price)
- 🗑️ **Delete Product** — permanent removal with temp file swap

### 💰 Stock Operations
- 💸 **Sell Product** — deducts stock, blocks sale if insufficient quantity
- 🛒 **Purchase Product** — adds stock, auto-updates quantity
- 📊 **View Transactions** — full history of all sell & purchase operations

### ⚠️ Smart Alerts
- **Low Stock Warning** — automatic alert when product quantity drops below 5

### 💾 Data Persistence
- All data saved to flat files — survives program restart
- Four files: `users.txt`, `products.txt`, `transactions.txt`, `temp.txt`

---

## 🎬 Demo

```
========== Inventory Management System ==========

1. Register
2. Login
3. Exit

Enter Choice: 2

Enter Username: admin
Enter Password: 1234

Login Successful.

========== MAIN MENU ==========
1. Add Product
2. View Products
3. Search Product
4. Update Product
5. Delete Product
6. Sell Product
7. Purchase Product
8. View Transactions
9. Logout

Enter Choice: 6

Enter Product ID to Sell: 101
Enter Quantity to Sell: 3

Product Sold Successfully.

Enter Choice: 2

========== PRODUCT LIST ==========

Product ID: 101
Product Name: Rice (1kg)
Quantity: 2
Price: 150
⚠ Low Stock Warning!
--------------------------------
```

---

## 📁 Project Structure

```
Inventory-Management-System/
│
├── main.cpp                # Main source code
├── users.txt               # Registered usernames & passwords
├── products.txt            # All product records
├── transactions.txt        # Sell & purchase transaction log
└── README.md               # Project documentation
```

---

## 🛠️ Concepts Used

| Concept | Usage in Project |
|---|---|
| `struct Product` | Custom data type: ID, Name, Quantity, Price |
| File Handling (`fstream`) | Read/write all data to flat files |
| `getline()` with `\|` delimiter | Parsing pipe-separated product records |
| Temp file swap technique | Safe update, delete, sell & purchase |
| Selective update sub-menu | Update only chosen field, preserve others |
| Stock validation | Block sell if sellQty > currentQty |
| Transaction logging | Auto-append every sell/purchase to file |
| Low stock alert | Threshold check (qty < 5) in viewProducts() |
| `atoi()` | String-to-integer conversion from file |
| 10 modular functions | Clean separation of responsibilities |
| `ios::app` | Append mode for transactions & users |
| `remove()` & `rename()` | File replacement after modifications |

---

## ▶️ How to Run

### Requirements
- Any C++ compiler (GCC, MinGW, MSVC)
- IDE: Dev C++, VS Code, Code::Blocks, or any terminal

### Steps

**Option 1 — Using Dev C++ / Code::Blocks:**
1. Open `main.cpp` in your IDE
2. Click **Compile & Run**

**Option 2 — Using Terminal (GCC):**
```bash
# Compile
g++ main.cpp -o inventory

# Run
./inventory        # Linux/Mac
inventory.exe      # Windows
```

> ⚠️ All `.txt` files will be **created automatically** on first run in the same directory as the executable.

---

## 🗂️ File Storage Structure

### `users.txt`
```
username password
admin 1234
mehran pass123
```

### `products.txt`
```
productID|productName|quantity|price
101|Rice (1kg)|50|150
102|Sugar (1kg)|3|120
103|Flour (5kg)|20|450
```

### `transactions.txt`
```
Sold 3 Rice (1kg)
Purchased 10 Sugar (1kg)
Sold 1 Flour (5kg)
```

---

## 🔧 Functions Overview

| Function | Description |
|---|---|
| `main()` | Entry point — login/register menu & session loop |
| `registerUser()` | Registers user with duplicate username check |
| `login()` | Verifies credentials, returns `true`/`false` |
| `addProduct()` | Adds new product with duplicate ID validation |
| `viewProducts()` | Displays all products with low stock alert |
| `searchProduct()` | Finds product by ID |
| `updateProduct()` | Selective field update via sub-menu |
| `deleteProduct()` | Deletes product using temp file swap |
| `sellProduct()` | Deducts stock, logs transaction, blocks oversell |
| `purchaseProduct()` | Adds stock, logs transaction |
| `viewTransactions()` | Displays full transaction history |

---

## 📚 What I Learned

- How to build a **selective update system** that only modifies the chosen field while preserving all others
- How to implement **real-time stock validation** — blocking a sale when stock is insufficient
- How to create an **automatic transaction log** that records every operation
- How to build a **low stock alert system** with threshold checking
- How real **POS (Point of Sale)** and **ERP systems** work at their core
- Advanced use of the **temp file swap technique** for 4 different operations (update, delete, sell, purchase)
- How to manage **multiple flat files** for different data types in one system

---

## 🚀 Future Improvements

- [ ] Migrate to **OOP** with classes (Product, User, Transaction)
- [ ] Add **invoice/billing** generation on each sale
- [ ] Add **search by product name** in addition to ID
- [ ] Set **custom low stock threshold** per product
- [ ] Add **profit/loss report** based on buy/sell price
- [ ] Integrate **SQLite** for scalable database storage
- [ ] Build a **GUI** using Qt framework
- [ ] Add **date & time** to every transaction log entry

---

## 👨‍💻 Author

**Mehran Mansha**
- 🎓 BS Computer Science — University of Central Punjab (UCP), Lahore
- 💼 [LinkedIn](https://www.linkedin.com/in/mehranmansha1)
- 🐙 [GitHub](https://github.com/mehranmansha1)
- 📍  Gujranwala, Pakistan

---

## ⭐ Support

If you found this project useful or interesting, please give it a **star ⭐** on GitHub — it motivates me to keep building!

---

> *"First, solve the problem. Then, write the code."* — John Johnson
