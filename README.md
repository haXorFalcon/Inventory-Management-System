# Inventory Management System in C

**Project Documentation**

| | |
|---|---|
| **Course** | SE 133, Software Development Capstone Project |
| **Semester / Batch / Section** | Fall 2026, Batch 46, Section F1 |
| **Group** | 02 |
| **Course Teacher** | Dr. Md Fazla Elahe, Associate Professor & Associate Head |
| **University** | Department of Software Engineering, Daffodil International University |
| **Source file** | `main.c` (2,300+ lines of C) |
| **Proposal submitted** | 10/10/2026 |

### Team Members

| Name | ID |
|---|---|
| Mohammad Obaidullah | 253-35-260 |
| Mohammed Meraj Bin Nur | 253-35-021 |
| Md. Masum Reza Munna | 253-35-359 |
| Md. Nur Nobe | 253-35-228 |
| Rashid Twaky | 253-35-727 |

---

## Table of Contents

1. [Introduction](#1-introduction)
2. [System Overview](#2-system-overview)
3. [User Roles and Access Control](#3-user-roles-and-access-control)
4. [Features and Modules](#4-features-and-modules)
5. [Data Design](#5-data-design)
6. [Program Structure](#6-program-structure)
7. [Key Algorithms and Design Decisions](#7-key-algorithms-and-design-decisions)
8. [Input Validation and Error Handling](#8-input-validation-and-error-handling)
9. [How to Build and Run](#9-how-to-build-and-run)
10. [User Guide (Walkthrough)](#10-user-guide-walkthrough)
11. [Proposal vs. Final Implementation](#11-proposal-vs-final-implementation)
12. [Test Scenarios](#12-test-scenarios)
13. [Known Limitations and Future Work](#13-known-limitations-and-future-work)
14. [C Concepts Demonstrated](#14-c-concepts-demonstrated)
15. [Appendix: Function Reference](#15-appendix-function-reference)

---

## 1. Introduction

### 1.1 Purpose
The **Inventory Management System (IMS)** is a console application written in C for a small retail store. It replaces manual registers and spreadsheets with a program that records products, suppliers and stock movements, and keeps the data saved on disk between runs.

### 1.2 Objectives

| # | Objective | How the program meets it |
|---|---|---|
| 1 | Reduce manual errors in stock recording | Every input is validated before it is saved |
| 2 | Provide accurate, current stock levels | Stock is updated directly in `products.dat` on every stock in, stock out and edit |
| 3 | Help avoid stockouts and overstocking | Low-stock flag, a Low-Stock report, and an oversell check on Stock Out |
| 4 | Keep a traceable record of inventory movement | Append-only `transactions.dat` with PURCHASE and SALE records and timestamps |
| 5 | Demonstrate core C concepts | Structs, pointers, functions, enums, dynamic memory, binary file I/O |

### 1.3 Technology

| Item | Detail |
|---|---|
| Language | C (compiled with GCC / MinGW) |
| Interface | Windows console (text-based menus) |
| Storage | Binary files (`fread` / `fwrite`), no database server |
| Libraries | `stdio.h`, `stdlib.h`, `string.h`, `time.h`, `ctype.h`, `math.h`, `limits.h`, `errno.h`, plus Windows-specific `windows.h` and `conio.h` |

---

## 2. System Overview

### 2.1 High-Level Architecture

```mermaid
flowchart TD
    A([Start: main]) --> B[Login: Password]
    B -->|3 failed attempts| X([Exit])
    B -->|Valid user + role| C[Main Menu - filtered by role]
    C --> P[Products]
    C --> V[View Products]
    C --> S[Search Products]
    C --> SI[Stock In]
    C --> SO[Stock Out]
    C --> SU[Suppliers]
    C --> T[Transactions]
    C --> R[Reports]
    C --> E([Close Application])

    P & V & S & SI & SO & SU & T & R --> F[(products.dat / suppliers.dat / transactions.dat)]
```

### 2.2 Data Flow

| Stage | Description |
|---|---|
| **Input** | Keyboard: menu choices, IDs, names, quantities, prices |
| **Processing** | Validation, search/filter, stock updates, report calculations |
| **Storage** | Three binary files in the program's working folder |
| **Output** | Formatted console tables and messages |

### 2.3 Data Files

| File | Holds | Write style |
|---|---|---|
| `products.dat` | All product records | Append on add; safe rewrite on update, delete, stock in and stock out |
| `suppliers.dat` | All supplier records | Append on add; safe rewrite on update/delete |
| `transactions.dat` | PURCHASE and SALE history | Append only |

Files are created automatically the first time data is added. No manual setup is required.

---

## 3. User Roles and Access Control

The system has three roles. After login, the main menu shows **only the options allowed for that role**, using a bitmask (`1` = Admin, `2` = Staff, `4` = Management).

### 3.1 Login Accounts

| Username | Password | Role |
|---|---|---|
| `admin` | `1234` | Administrator |
| `staff` | `staff123` | Store Staff |
| `user` | `user123` | Store Staff |
| `manager` | `manager123` | Management |

### 3.2 Permission Matrix

| Menu Option | Administrator | Store Staff | Management |
|---|:---:|:---:|:---:|
| Products (add / update / delete) | Yes | - | - |
| View Products | Yes | Yes | Yes |
| Search Products | Yes | Yes | Yes |
| Stock In | Yes | Yes | - |
| Stock Out | Yes | Yes | - |
| Suppliers | Yes | - | - |
| Transactions | Yes | - | Yes |
| Reports | Yes | - | Yes |
| Close Application | Yes | Yes | Yes |

### 3.3 Login Behaviour
- Username and password are requested; the password is **masked with `*`** while typing, and backspace works.
- The user gets **3 attempts**. After 3 failures the program exits.
- On success, the role name is shown (e.g. "Welcome, admin (Administrator)").

---

## 4. Features and Modules

### 4.1 Product Management (Admin only)

| Operation | What it does | Rules enforced |
|---|---|---|
| **Add** | Creates a new product | ID must be positive and unique; name not empty; quantity ≥ 0; purchase and selling price > 0; supplier must exist (or `0` to skip) |
| **Update** | Changes one field: name, quantity, buy price, sell price or supplier ID | Same validation as Add; ID cannot be changed |
| **Delete** | Removes a product | Asks for `y/N` confirmation showing name, ID and quantity |

After adding a product, the program asks "Add another product? (Y / N)" so several products can be entered in a row.

### 4.2 View Products (All roles)
Shows every product in a table: **ID, Name, Quantity, Purchase price, Selling price, Supplier ID and Supplier Name**. The supplier name is looked up from `suppliers.dat` ("Unknown" if the supplier no longer exists, `-` if none). Items with quantity **≤ 10** get a `*` low-stock flag.

```
****************************** PRODUCT LIST ******************************
ID     PRODUCT NAME           QUANTITY   PURCHASE   SELLING    SUP ID  SUPPLIER NAME
101    Rice 5kg               45         320.00     360.00     1       Fresh Foods Ltd
102    Cooking Oil 1L         8 *        150.00     175.00     -       -
(* = low stock, <= 10)
```

### 4.3 Search Products (All roles)

| Option | Behaviour |
|---|---|
| By ID | Exact match |
| By Name | Partial, **case-insensitive** match (e.g. "oil" finds "Cooking Oil 1L") |
| By Maximum Price | Products with selling price ≤ the entered value |
| By Minimum Price | Products with selling price ≥ the entered value |

If nothing matches, the screen shows "Product not found."

### 4.4 Stock In: New Shipment (Admin, Staff)
1. The user enters a product ID. The product name and current quantity are shown.
2. The user enters the received quantity (must be positive) and the supplier name (required).
3. The product quantity is increased, with a check against integer overflow.
4. A `PURCHASE` transaction is appended with an auto-incremented ID and a timestamp.
5. If the product ID does not exist, the user can choose **[1] Add a new product** or **[2] Return to main menu**.

### 4.5 Stock Out: Sale (Admin, Staff)
1. The user enters a product ID and a positive quantity.
2. The available stock is shown; the sale is rejected ("Insufficient stock") if the requested quantity exceeds it.
3. The product quantity is reduced and a `SALE` transaction is appended with an auto-incremented ID and a timestamp. The supplier field is left empty for sales.
4. The sale total (`quantity × selling price`) is shown on screen. The transaction file does not retain prices or totals.

### 4.6 Supplier Management (Admin only)

| Operation | Details |
|---|---|
| Add | Unique positive ID; name and phone required; email and address optional |
| Update | Change name, phone, email or address |
| Delete | Confirmation required |
| View All | Table of ID, name, phone, email, address (`-` shown for empty optional fields) |

### 4.7 Transactions (Admin, Management)
Three views, always sorted **newest first**: **All**, **Purchases only**, **Sales only**.

Columns: ID, Type, Product, Supplier/Note, Qty, Date/Time.

### 4.8 Reports (Admin, Management)

| Report | Output |
|---|---|
| **Total Stock Value** | Distinct products, total units, total purchase value, total retail value, potential gross margin |
| **Low-Stock Items** | Products at or below a threshold. The user can press Enter for the default (10) or type a custom value |
| **Recent Transactions** | The latest *N* transactions. Press Enter for the default (10) or type *N* |

**Formulas used**

```
Total Purchase Value   = Σ (quantity × purchasePrice)
Total Retail Value     = Σ (quantity × sellingPrice)
Potential Gross Margin = Total Retail Value − Total Purchase Value
Sale Total (Stock Out) = quantity × sellingPrice   (shown on screen)
```

---

## 5. Data Design

### 5.1 Record Structures

```c
typedef struct {            // Product  -> products.dat
    int   id;
    char  name[50];
    int   quantity;
    float purchasePrice;
    float sellingPrice;
    int   supplierId;       // 0 if none
} Product;

typedef struct {            // Supplier -> suppliers.dat
    int  id;
    char name[50];
    char phone[20];
    char email[50];
    char address[100];
} Supplier;

typedef struct {            // Transaction -> transactions.dat
    int  id;
    char type[12];          // "PURCHASE" or "SALE"
    char productName[50];
    char supplier[50];      // empty for sales
    int  quantity;
    char date[30];          // YYYY-MM-DD HH:MM:SS
} PurchaseTransaction;
```

### 5.2 Relationships

```mermaid
erDiagram
    SUPPLIER ||--o{ PRODUCT : "supplies (supplierId)"
    PRODUCT  ||--o{ TRANSACTION : "stock movement (productName)"

    PRODUCT {
        int id PK
        string name
        int quantity
        float purchasePrice
        float sellingPrice
        int supplierId FK
    }
    SUPPLIER {
        int id PK
        string name
        string phone
        string email
        string address
    }
    TRANSACTION {
        int id PK
        string type
        string productName
        string supplier
        int quantity
        string date
    }
```

### 5.3 Role Types

```c
typedef enum { ROLE_NONE = -1, ROLE_ADMIN = 1, ROLE_STAFF = 2, ROLE_MANAGEMENT = 3 } UserRole;
```

Menus are described by a `MenuItem` struct (`label`, `action`, `allowedRoles`), so adding a new role or menu option only means editing a table, not rewriting logic.

---

## 6. Program Structure

### 6.1 Navigation Map

```mermaid
flowchart LR
    M[Main Menu] --> PM[Products Menu] --> AP[Add] & DP[Delete] & UP[Update]
    M --> VW[View Products]
    M --> SR[Search]
    M --> SIN[Stock In]
    M --> SOUT[Stock Out]
    M --> SM[Suppliers Menu] --> AS[Add] & US[Update] & DS[Delete] & VS[View]
    M --> TM[Transactions Menu] --> TA[All] & TP[Purchases] & TS[Sales]
    M --> RM[Reports Menu] --> R1[Stock Value] & R2[Low Stock] & R3[Recent Transactions]
```

### 6.2 Code Organisation (in `main.c`)

| Section | Functions |
|---|---|
| Console helpers | `gotoxy`, `readName` |
| Authentication | `Password`, `authenticateUser`, `getRoleName` |
| Menu system | `mainmenu`, `roleBit`, plus `ALL_MENU_ITEMS[]` table |
| File helpers | `readProduct`, `writeProduct`, `readSupplier`, `writeSupplier`, `findProductById`, `findSupplierById`, `rewriteProduct`, `rewriteSupplier`, `productExists`, `loadTransactions` |
| Utility | `containsIgnoreCase`, `promptExistingSupplierId`, `promptAddAnother`, `displayTransactionsList` |
| Product module | `products`, `addProduct`, `updateProduct`, `deleteProduct`, `view`, `search` |
| Stock module | `stockin`, `stockout` |
| Supplier module | `suppliers`, `addSupplier`, `updateSupplier`, `deleteSupplier`, `viewSuppliers` |
| Transaction module | `transactions`, `viewTransactions` |
| Report module | `reports`, `reportStockValue`, `reportLowStock`, `reportRecentTransactions` |

---

## 7. Key Algorithms and Design Decisions

### 7.1 Safe Update and Delete (temp file + atomic replace)
Binary files cannot be edited in the middle, so `rewriteProduct()` and `rewriteSupplier()` use this approach. The same function also saves the new quantity after every Stock In and Stock Out.

```mermaid
flowchart TD
    A[Open products.dat for reading] --> B[Create products.tmp]
    B --> C[Copy every record to the temp file]
    C --> D{ID matches?}
    D -->|Update| E[Write the new version instead]
    D -->|Delete| F[Skip the record]
    D -->|No| G[Copy unchanged]
    E & F & G --> H[Close both files and check for errors]
    H --> I[MoveFileExA: replace products.dat with the temp file]
```

If **any** step fails, the temp file is deleted and the original file is left untouched, so a failed write cannot corrupt the data. `MOVEFILE_WRITE_THROUGH` makes Windows flush the replacement to disk before returning.

**Return codes:** `1` success, `-1` ID not found, `-2` I/O error.

### 7.2 Role-Based Menu with a Bitmask
Each menu item stores a bitmask of the roles allowed to see it. At login the program copies only the permitted items into a `visible[]` array and numbers them from 1, so every user sees a clean menu with no unavailable options.

### 7.3 Partial, Case-Insensitive Search
`containsIgnoreCase()` slides through the text and compares characters after `tolower()`, so "RICE", "rice" and "Rice" all match "Rice 5kg".

### 7.4 Dynamic Memory for Transactions
`loadTransactions()` reads the transaction file into a dynamic array. The array starts at 16 slots and **doubles with `realloc()`** when full, so there is no fixed upper limit. The list is shown from the end to the start to get "newest first". Memory is released with `free()` after display.

### 7.5 Sequential Transaction IDs
On every Stock In and Stock Out, the program scans `transactions.dat`, finds the highest ID, and uses `highest + 1`. IDs are therefore unique and increasing even after a restart. Stock Out also guards against the ID reaching `INT_MAX`.

### 7.6 Overflow and Oversell Protection
- **Stock In:** before adding stock, the program checks `stockQuantity > INT_MAX - product.quantity` to prevent integer overflow.
- **Stock Out:** the requested quantity is compared with the available stock, so stock can never become negative.

### 7.7 Robust File Reading
`readProduct()` and `readSupplier()` return three states: **1** (record read), **0** (end of file) and **-1** (read error / corrupt file). Callers show "Invalid products.dat data." on -1 instead of silently continuing.

### 7.8 Console UI
`gotoxy()` (using the Windows API `SetConsoleCursorPosition`) places text at exact screen positions. Menus are drawn with box-drawing characters (`\xC9`, `\xCD`, `\xBB`, etc.) for a framed look.

---

## 8. Input Validation and Error Handling

| Input | Check | Message shown |
|---|---|---|
| Menu choice | Must be a valid option | "Wrong Entry!! Please re-enter correct option" |
| IDs | Must be numeric and > 0 | "Invalid product ID." |
| Duplicate ID | Checked before saving | "Product ID already exists." / "Supplier ID already exists." |
| Name / Phone / Supplier name | Must not be empty | "Product name cannot be empty." |
| Product quantity | Integer ≥ 0 | "Invalid quantity." |
| Stock In / Stock Out quantity | Integer > 0 | "Quantity must be a positive number." |
| Stock Out quantity | Must not exceed available stock | "Insufficient stock. Available quantity: N" |
| Prices | Finite number > 0 (`isfinite`) | "Purchase price must be positive." |
| Supplier ID on product | Must exist, or `0` to skip | "Supplier ID not found. Enter a valid ID or 0 to skip." |
| Delete | Requires `y` / `Y` | "Deletion cancelled." |
| Report inputs | Numeric, range-checked (`strtol` + `errno`) | "Invalid threshold." / "Invalid number." |
| File errors | Every `fopen`, `fwrite`, `fclose` result is checked | "Unable to open products.dat." etc. |
| Corrupt file | Detected by `ferror` | "Invalid products.dat data." |

Extra safety: after each `scanf`, the leftover input line is flushed with `while (getchar() != '\n');` so bad input cannot leak into the next prompt.

---

## 9. How to Build and Run

### Requirements
- **Windows** (the program uses `windows.h` and `conio.h`)
- GCC (MinGW-w64) or any C compiler that supports C99

### Build

```bash
gcc main.c -o ims.exe
```

### Run

```bash
ims.exe
```

Run it from the folder where you want the `.dat` data files to be created.

---

## 10. User Guide (Walkthrough)

### 10.1 Login
Enter a username and password (for example `admin` / `1234`). The password appears as `*`.

### 10.2 Typical Admin Flow

| Step | Action |
|---|---|
| 1 | **Suppliers → Add Supplier** (ID `1`, name, phone) |
| 2 | **Products → Add Product** (ID `101`, "Rice 5kg", qty 45, buy 320, sell 360, supplier `1`) |
| 3 | **Stock In** (product `101`, quantity 20, supplier name) |
| 4 | **Stock Out** (product `101`, quantity 5); the sale total is displayed |
| 5 | **View Products** to confirm the new quantity (60) and supplier name |
| 6 | **Transactions → View All / Purchases / Sales** to see the logged movements |
| 7 | **Reports → Total Stock Value** |

### 10.3 Navigation Tips
- Menus react to a **single key press** (no Enter needed).
- Most screens end with "Press any key to return…".
- Every submenu has a **Back to Main Menu** option.

---

## 11. Proposal vs. Final Implementation

This section compares the submitted proposal and SRS with the final `main.c`.

### 11.1 Functional Requirements Status

| ID | Requirement | Status | Notes |
|---|---|---|---|
| FR-1 | Login, role-based access, exit after 3 failures | Implemented | Three roles; password masked |
| FR-2 | Add / update / delete products with validation | Implemented | Duplicate IDs rejected; delete needs confirmation |
| FR-3 | View all products, flag low stock | Implemented + extended | `*` flag at quantity ≤ 10; supplier name column added |
| FR-4 | Search by ID or name | Implemented + extended | Added search by max and min price |
| FR-5 | Stock In | Implemented, changed | Product selected by ID; supplier entered as **name**; Staff may also use it; if product is missing, user can add it |
| FR-6 | Stock Out (sale) | Implemented, changed | Positive quantity, insufficient-stock check, stock reduction and `SALE` logging; the sale total is shown on screen but **not stored** in the log |
| FR-7 | Supplier management | Implemented | Add, update, delete, view |
| FR-8 | Transaction history (append-only) | Implemented, changed | Purchases and sales logged, newest first; the record has no product ID, unit price or total |
| FR-9 | Reports | Implemented + extended | Threshold and *N* are user-configurable; added retail value and margin |
| FR-10 | Persistence | Implemented, changed | See 11.2 |

**Summary:** 6 implemented (FR-1, 2, 3, 4, 7, 9), 4 implemented with changes (FR-5, 6, 8, 10), 0 pending.

### 11.2 What Changed From the Proposal

| Area | Proposal | Final implementation |
|---|---|---|
| **Data loading** | Load files into arrays at start-up, save after each change | Each operation reads/writes the file directly (no start-up load), which keeps the file always current |
| **Data folder** | Files in a dedicated `data/` folder | Files are created in the program's working folder |
| **Missing files** | Create an empty file at start-up | Files are created on first write; missing files are handled as "no records" |
| **Transaction record** | `transId`, `type` (char), `productId`, `quantity`, `unitPrice`, `totalAmount`, `dateTime[20]` | `id`, `type[12]` (text), `productName`, `supplier` (name), `quantity`, `date[30]` |
| **Sale total** | Logged with the sale | Displayed on screen only |
| **Date format** | `DD-MM-YYYY HH:MM` | `YYYY-MM-DD HH:MM:SS` |
| **Stock In access** | Admin only | Admin and Staff |
| **Update/delete method** | Not specified | Temp-file rewrite with atomic replace (safer) |
| **Roles** | Admin, Staff, Management | Same three roles, enforced by a menu bitmask |
| **Menu** | 8 options, with Stock Out and Reports | 9 options: added a dedicated **Transactions** menu |
| **Portability (NFR-6)** | Windows, Linux, macOS with standard C only | **Windows only** (`windows.h`, `conio.h`, `cls`, `MoveFileExA`) |

### 11.3 Added Beyond the Proposal
- Search by **maximum** and **minimum** price
- Separate **Transactions** menu with All / Purchases / Sales filters
- **Retail value** and **potential gross margin** in the stock value report
- Custom **low-stock threshold** and custom *N* for recent transactions
- **Supplier ID validation** when assigning a supplier to a product
- **Supplier name** shown in the product list
- **Prompt to add a new product** directly from Stock In when the ID is unknown
- "Add another?" prompt after adding a product or supplier
- Integer-overflow protection and atomic file replacement

### 11.4 Non-Functional Requirements Status

| ID | Requirement | Status |
|---|---|---|
| NFR-1 | Performance (5,000 products < 1 s) | Expected to be met, since operations are single sequential file scans. Formal timing test not done |
| NFR-2 | Reliability, no crash on invalid input | Met: every file call and input is checked |
| NFR-3 | Security | Partly met: password hidden while typing; **credentials are hard-coded** and there is no `data/` folder |
| NFR-4 | Usability | Met: numbered, framed menus with clear messages |
| NFR-5 | Maintainability | Met: one function per task, table-driven menu |
| NFR-6 | Portability | Not met: Windows only |
| NFR-7 | Data integrity | Met: unique IDs, validation, stock never negative |
| NFR-8 | Capacity | Met: no hard limit in code; file-based, transactions use a growing array |

---

## 12. Test Scenarios

Expected behaviour for each proposal test case, based on the current code.

| TC | Scenario | Expected result |
|---|---|---|
| TC-01 | Log in with wrong credentials 3 times | Message "Three failed attempts. Exiting application." and program closes |
| TC-01 | Log in as `manager` | Menu shows only View, Search, Transactions, Reports, Close |
| TC-01 | Log in as `staff` | Menu shows View, Search, Stock In, Stock Out, Close |
| TC-02 | Add a product with an existing ID | "Product ID already exists." |
| TC-02 | Add a product with price `0` or negative | "Purchase price must be positive." |
| TC-03 | View products when some have quantity ≤ 10 | Those rows show `*` |
| TC-04 | Search name `oil` | Matches "Cooking Oil 1L" regardless of case |
| TC-04 | Search an ID that does not exist | "Product not found." |
| TC-05 | Stock In 20 units for a product with 45 | New quantity 65; a `PURCHASE` transaction appears |
| TC-05 | Stock In with quantity `0` or `-5` | "Quantity must be a positive number." |
| TC-05 | Stock In with an unknown product ID | Offers to add a new product or return to the menu |
| TC-06 | Stock Out with quantity within available stock | Quantity is reduced; a `SALE` transaction appears; sale total is shown |
| TC-06 | Stock Out with quantity above available stock | "Insufficient stock"; quantity remains unchanged |
| TC-06 | Stock Out with zero/negative quantity | "Quantity must be a positive number." |
| TC-07 | Add, update, delete a supplier | Each succeeds and shows in View All Suppliers |
| TC-08 | View transactions (All, Purchases, Sales) | Newest first; each filter shows only its type; no edit option exists |
| TC-09 | Low-stock report with threshold `5` | Only items with quantity ≤ 5 |
| TC-10 | Close and reopen the program | All products, suppliers and transactions are still present |

---

## 13. Known Limitations and Future Work

### 13.1 Known Limitations

| # | Limitation | Impact |
|---|---|---|
| 1 | Windows-only code | Does not build on Linux or macOS as written |
| 2 | Hard-coded usernames and passwords (plain text), and a credential hint is shown on the login screen | Fine for a course demo, not for real use |
| 3 | Transactions store product **name** and supplier **name**, not IDs; no price or total | Renaming a product or supplier does not update old transactions; sale totals are displayed but not persisted |
| 4 | Updating quantity via Update Product does **not** create a transaction | Manual quantity edits are not in the audit trail |
| 5 | Deleting a supplier does not check whether products still reference it | A product may point to a supplier ID that no longer exists (shown as "Unknown") |
| 6 | Stock is saved before the transaction is written | If writing the log fails, the user is warned, but the movement is missing from history |
| 7 | Menus call each other recursively (e.g. a screen calls `mainmenu()` when done) | In very long sessions, the call stack grows; a loop-based design would be safer |
| 8 | The permission parameter is named `isAdmin` in most functions though it carries the role value | Naming only; behaviour is correct |
| 9 | Role checks happen through menu visibility only | Acceptable here because the only entry point is the menu |

### 13.2 Planned Improvements

1. Extend the transaction record with `productId`, `unitPrice` and `totalAmount`, as in the proposal.
2. Log a transaction for manual quantity adjustments.
3. Block (or warn on) deleting a supplier that is still linked to products.
4. Move credentials to a file with hashed passwords.
5. Replace Windows-specific calls to make the program portable.
6. Replace recursive menu calls with a loop-based navigation.

---

## 14. C Concepts Demonstrated

| Concept | Where it is used |
|---|---|
| **Structures** (`struct`, `typedef`) | `Product`, `Supplier`, `PurchaseTransaction`, `MenuItem`, `UserAccount` |
| **Enumerations** | `UserRole`, `MenuAction` |
| **Arrays** | Menu table, account table, `visible[]` menu list |
| **Pointers** | File pointers, out-parameters (`Product *outProduct`), string handling |
| **Functions and modular design** | One function per task; helper functions for file I/O |
| **Binary file handling** | `fopen`, `fread`, `fwrite`, `fflush`, `fclose`, `remove` |
| **Dynamic memory** | `realloc` / `free` in `loadTransactions()` |
| **String functions** | `strcmp`, `strncpy`, `strcspn`, `strtol`, `snprintf` |
| **Bitwise operators** | Role permission masks `(1 << n)` and `&` |
| **Time functions** | `time`, `localtime`, `strftime` for timestamps |
| **Error handling** | Return-code conventions, `errno`, `ferror` |
| **Input safety** | Validation, buffer-size limits, input flushing |

---

## 15. Appendix: Function Reference

| Function | Purpose |
|---|---|
| `main()` | Calls login, then opens the main menu for the user's role |
| `Password()` | Login screen with masked password and 3 attempts; returns the role |
| `authenticateUser()` | Checks a username/password pair against the account table |
| `getRoleName()` | Converts a role number to text |
| `roleBit()` | Converts a role to its permission bit |
| `mainmenu()` | Builds and shows the role-filtered main menu |
| `gotoxy()` | Moves the console cursor to a column/row |
| `readName()` | Reads a line of text safely and strips the newline |
| `products()` | Products submenu |
| `addProduct()` | Validates and appends a new product |
| `updateProduct()` | Edits one field of a product |
| `deleteProduct()` | Deletes a product after confirmation |
| `view()` | Lists all products with supplier ID and supplier name |
| `search()` | Search by ID, name, max price or min price |
| `stockin()` | Adds stock and logs a `PURCHASE` |
| `stockout()` | Reduces stock, logs a `SALE`, and displays the sale total |
| `suppliers()` | Suppliers submenu |
| `addSupplier()` / `updateSupplier()` / `deleteSupplier()` / `viewSuppliers()` | Supplier CRUD |
| `transactions()` | Transactions submenu |
| `viewTransactions()` | Shows all, purchase-only or sale-only history |
| `loadTransactions()` | Loads the transaction file into a dynamic array |
| `displayTransactionsList()` | Prints transactions newest first, with an optional limit |
| `reports()` | Reports submenu |
| `reportStockValue()` | Totals units, purchase value, retail value and margin |
| `reportLowStock()` | Lists products at or below a threshold |
| `reportRecentTransactions()` | Shows the latest *N* transactions |
| `readProduct()` / `writeProduct()` | Read/write one `Product` record |
| `readSupplier()` / `writeSupplier()` | Read/write one `Supplier` record |
| `findProductById()` / `findSupplierById()` | Look up a record by ID |
| `rewriteProduct()` / `rewriteSupplier()` | Safe update/delete (and stock change) using a temp file |
| `productExists()` | Checks for a duplicate product ID |
| `promptExistingSupplierId()` | Asks for a supplier ID until a valid one (or `0`) is given |
| `promptAddAnother()` | Asks Y/N whether to add another product or supplier |
| `containsIgnoreCase()` | Case-insensitive substring search |
