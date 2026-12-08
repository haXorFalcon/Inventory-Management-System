<div align="center">

# Inventory Management System in C

![C](https://img.shields.io/badge/Language-C-4f46e5?style=for-the-badge&logo=c&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Windows_Console-0284c7?style=for-the-badge&logo=windows&logoColor=white)
![Storage](https://img.shields.io/badge/Storage-Binary_Files-d97706?style=for-the-badge&logo=sqlite&logoColor=white)
![Course](https://img.shields.io/badge/Course-SE_133-0d9488?style=for-the-badge&logo=bookstack&logoColor=white)

**Project Documentation: Final Implementation Report**

*A console-based stock, supplier and transaction manager for a small retail store, with role-based access and file storage.*

</div>

---

## Project Information

| | |
|---|---|
| **Course** | SE 133, Software Development Capstone Project |
| **Semester / Batch / Section** | Fall 2026 / Batch 46 / Section F1 |
| **Group** | 02 |
| **Course Teacher** | Dr. Md Fazla Elahe, Associate Professor & Associate Head |
| **University** | Department of Software Engineering, Daffodil International University |
| **Source file** | `main.c` (2,300+ lines of C) |
| **Proposal submitted** | 10/10/2026 |

### Team

| Name | ID |
|---|---|
| Mohammad Obaidullah | 253-35-260 |
| Mohammed Meraj Bin Nur | 253-35-021 |
| Md. Masum Reza Munna | 253-35-359 |
| Md. Nur Nobe | 253-35-228 |
| Rashid Twaky | 253-35-727 |

---

## At a Glance

| ![roles](https://img.shields.io/badge/3-User_Roles-4f46e5?style=for-the-badge) | ![files](https://img.shields.io/badge/3-Data_Files-0d9488?style=for-the-badge) | ![menu](https://img.shields.io/badge/9-Menu_Options-d97706?style=for-the-badge) | ![fr](https://img.shields.io/badge/10/10-Requirements_Covered-16a34a?style=for-the-badge) |
|:---:|:---:|:---:|:---:|

**Contents:** [How it works](#how-it-works) · [Roles](#roles-and-access) · [Features](#features) · [Data](#data-design) · [Techniques](#key-techniques) · [Validation](#validation-and-error-handling) · [Proposal vs Final](#proposal-vs-final) · [Limitations](#limitations-and-next-steps) · [Build & Run](#build-and-run)

---

## How It Works

Every session follows the same path: **log in**, get a **menu that matches your role**, work in a **module**, and the data is **saved to disk**.

```mermaid
flowchart LR
    A([Start]) --> B[Login<br/>masked password<br/>3 attempts]
    B -->|valid| C[Role-based<br/>Main Menu]
    B -->|3 failures| X([Exit])
    C --> D[Modules]
    D --> E[(products.dat<br/>suppliers.dat<br/>transactions.dat)]

    classDef login fill:#4f46e5,stroke:#312e81,color:#fff
    classDef menu fill:#0d9488,stroke:#115e59,color:#fff
    classDef mod fill:#0284c7,stroke:#075985,color:#fff
    classDef data fill:#d97706,stroke:#92400e,color:#fff
    classDef stop fill:#e11d48,stroke:#9f1239,color:#fff
    class B login
    class C menu
    class D mod
    class E data
    class X stop
```

---

## Roles and Access

![Admin](https://img.shields.io/badge/Admin-Full_control-4f46e5?style=flat-square) ![Staff](https://img.shields.io/badge/Staff-Stock_in_out_and_lookup-0d9488?style=flat-square) ![Management](https://img.shields.io/badge/Management-Reports_and_history-d97706?style=flat-square)

The main menu is filtered with a bitmask (`1` = Admin, `2` = Staff, `4` = Management), so users only see what they may use.

| Menu option | Admin | Staff | Management |
|---|:---:|:---:|:---:|
| Products (add / update / delete) | ![Y](https://img.shields.io/badge/-YES-16a34a?style=flat-square) | ![N](https://img.shields.io/badge/-NO-9ca3af?style=flat-square) | ![N](https://img.shields.io/badge/-NO-9ca3af?style=flat-square) |
| View and Search Products | ![Y](https://img.shields.io/badge/-YES-16a34a?style=flat-square) | ![Y](https://img.shields.io/badge/-YES-16a34a?style=flat-square) | ![Y](https://img.shields.io/badge/-YES-16a34a?style=flat-square) |
| Stock In | ![Y](https://img.shields.io/badge/-YES-16a34a?style=flat-square) | ![Y](https://img.shields.io/badge/-YES-16a34a?style=flat-square) | ![N](https://img.shields.io/badge/-NO-9ca3af?style=flat-square) |
| Stock Out | ![Y](https://img.shields.io/badge/-YES-16a34a?style=flat-square) | ![Y](https://img.shields.io/badge/-YES-16a34a?style=flat-square) | ![N](https://img.shields.io/badge/-NO-9ca3af?style=flat-square) |
| Suppliers | ![Y](https://img.shields.io/badge/-YES-16a34a?style=flat-square) | ![N](https://img.shields.io/badge/-NO-9ca3af?style=flat-square) | ![N](https://img.shields.io/badge/-NO-9ca3af?style=flat-square) |
| Transactions and Reports | ![Y](https://img.shields.io/badge/-YES-16a34a?style=flat-square) | ![N](https://img.shields.io/badge/-NO-9ca3af?style=flat-square) | ![Y](https://img.shields.io/badge/-YES-16a34a?style=flat-square) |

**Demo accounts:** `admin / 1234` · `staff / staff123` · `user / user123` · `manager / manager123`

---

## Features

```mermaid
mindmap
  root((IMS))
    Products
      Add
      Update
      Delete
    Stock
      Stock In
      Stock Out
    Lookup
      View all
      Search
    Suppliers
      Add
      Update
      Delete
      View
    Transactions
      All
      Purchases
      Sales
    Reports
      Stock value
      Low stock
      Recent transactions
```

| Module | What it does | Highlights | Status |
|---|---|---|---|
| **Products** | Add, update, delete products | Unique positive ID, quantity at least 0, prices above 0, delete needs `y/N` confirmation | ![Done](https://img.shields.io/badge/-DONE-16a34a?style=flat-square) |
| **View** | Table of all products | Shows supplier ID and supplier name; low-stock flag `*` at quantity 10 or less | ![Done](https://img.shields.io/badge/-DONE-16a34a?style=flat-square) |
| **Search** | Find products | By ID, partial name (case-insensitive), maximum price, minimum price | ![Done](https://img.shields.io/badge/-DONE-16a34a?style=flat-square) |
| **Stock In** | Record a shipment | Updates quantity, logs a PURCHASE with supplier name, overflow-safe; unknown ID offers to add the product | ![Done](https://img.shields.io/badge/-DONE-16a34a?style=flat-square) |
| **Stock Out** | Record a sale | Refuses quantity above available stock, reduces stock, logs a SALE, shows the sale total | ![Done](https://img.shields.io/badge/-DONE-16a34a?style=flat-square) |
| **Suppliers** | Manage supplier records | Add, update, delete, view; name and phone required | ![Done](https://img.shields.io/badge/-DONE-16a34a?style=flat-square) |
| **Transactions** | Stock movement history | Append-only, newest first; views: All, Purchases, Sales | ![Done](https://img.shields.io/badge/-DONE-16a34a?style=flat-square) |
| **Reports** | Management insight | Stock value and margin, low stock (custom threshold), latest N transactions | ![Done](https://img.shields.io/badge/-DONE-16a34a?style=flat-square) |

**Stock Out flow**

```mermaid
flowchart LR
    A[Enter product ID] --> B{Product found?}
    B -->|No| X[Product ID not found]
    B -->|Yes| C[Enter quantity]
    C --> D{Quantity valid and<br/>within stock?}
    D -->|No| Y[Insufficient stock<br/>nothing saved]
    D -->|Yes| E[Reduce stock<br/>in products.dat]
    E --> F[Append SALE to<br/>transactions.dat]
    F --> G[Show new quantity<br/>and sale total]

    classDef step fill:#4f46e5,stroke:#312e81,color:#fff
    classDef ok fill:#16a34a,stroke:#166534,color:#fff
    classDef bad fill:#e11d48,stroke:#9f1239,color:#fff
    class A,C,E,F step
    class G ok
    class X,Y bad
```

**Sample product list screen**

```
****************************** PRODUCT LIST ******************************
ID     PRODUCT NAME           QUANTITY   PURCHASE   SELLING    SUP ID  SUPPLIER NAME
101    Rice 5kg               45         320.00     360.00     1       Fresh Foods Ltd
102    Cooking Oil 1L         8 *        150.00     175.00     -       -
(* = low stock, <= 10)
```

**Report formulas**

```
Total Purchase Value   = sum(quantity x purchasePrice)
Total Retail Value     = sum(quantity x sellingPrice)
Potential Gross Margin = Total Retail Value - Total Purchase Value
Sale Total (Stock Out) = quantity x sellingPrice   (shown on screen)
```

---

## Data Design

Three fixed-size record types are stored in binary files using `fwrite()` and `fread()`.

```mermaid
erDiagram
    SUPPLIER ||--o{ PRODUCT : supplies
    PRODUCT ||--o{ TRANSACTION : "stock movement"

    SUPPLIER {
        int id PK
        string name
        string phone
        string email
        string address
    }
    PRODUCT {
        int id PK
        string name
        int quantity
        float purchasePrice
        float sellingPrice
        int supplierId FK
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

| File | Holds | Write style |
|---|---|---|
| `products.dat` | Product records | Append on add; safe rewrite on update, delete and stock change |
| `suppliers.dat` | Supplier records | Append on add; safe rewrite on update/delete |
| `transactions.dat` | PURCHASE and SALE records | Append only (history cannot be edited) |

Files are created automatically the first time data is added.

<details>
<summary><b>Show the C structures</b></summary>

```c
typedef struct {            // products.dat
    int   id;
    char  name[50];
    int   quantity;
    float purchasePrice;
    float sellingPrice;
    int   supplierId;       // 0 if none
} Product;

typedef struct {            // suppliers.dat
    int  id;
    char name[50], phone[20], email[50], address[100];
} Supplier;

typedef struct {            // transactions.dat
    int  id;
    char type[12];          // "PURCHASE" or "SALE"
    char productName[50];
    char supplier[50];      // empty for sales
    int  quantity;
    char date[30];          // YYYY-MM-DD HH:MM:SS
} PurchaseTransaction;
```

</details>

---

## Key Techniques

| Technique | How it works | Why it matters |
|---|---|---|
| **Safe rewrite** | Updates write to a temp file, then `MoveFileExA` swaps it in | A failed write never corrupts the original file |
| **Bitmask menus** | Each menu item stores allowed roles as bits | Adding a role means editing a table, not logic |
| **Smart search** | `containsIgnoreCase()` lowercases while comparing | "RICE" finds "Rice 5kg" |
| **Dynamic array** | Transactions load into a list that starts at 16 and doubles with `realloc()` | No fixed upper limit |
| **Sequential IDs** | New transaction ID is the highest existing ID plus one (Stock Out also guards against `INT_MAX`) | Unique even after restart |
| **Overflow guard** | Stock In checks `qty > INT_MAX - current` before adding stock | Prevents integer overflow |
| **Oversell guard** | Stock Out rejects a quantity above available stock | Stock can never go negative |
| **Supplier lookup** | View Products looks up each supplier ID to show the supplier name | Readable list; shows "Unknown" if the supplier was deleted |
| **Safe file reads** | Read helpers return 1 (ok), 0 (end), -1 (error) | Corrupt files are reported, not ignored |

**Safe update and delete flow**

```mermaid
flowchart LR
    A[Open products.dat] --> B[Create products.tmp]
    B --> C{Record ID matches?}
    C -->|Update| D[Write new version]
    C -->|Delete| E[Skip record]
    C -->|No| F[Copy unchanged]
    D & E & F --> G[Close and check errors]
    G -->|OK| H[Replace original file]
    G -->|Error| I[Delete temp, keep original]

    classDef ok fill:#16a34a,stroke:#166534,color:#fff
    classDef bad fill:#e11d48,stroke:#9f1239,color:#fff
    classDef step fill:#4f46e5,stroke:#312e81,color:#fff
    class H ok
    class I bad
    class A,B,D,E,F,G step
```

---

## Validation and Error Handling

| Input | Rule | Message |
|---|---|---|
| Menu choice | Must be a valid option | "Wrong Entry!! Please re-enter correct option" |
| IDs | Numeric and above 0, no duplicates | "Invalid product ID." / "Product ID already exists." |
| Name, phone, supplier name | Not empty | "Product name cannot be empty." |
| Quantity | Whole number 0 or more when adding a product; above 0 for Stock In and Stock Out | "Quantity must be a positive number." |
| Stock Out quantity | Cannot exceed available stock | "Insufficient stock. Available quantity: N" |
| Prices | Finite number above 0 | "Purchase price must be positive." |
| Supplier on product | Must exist, or `0` to skip | "Supplier ID not found." |
| Delete | Needs `y` / `Y` | "Deletion cancelled." |
| Files | Every `fopen`, `fwrite`, `fclose` is checked | "Unable to open products.dat." |

---

## Proposal vs Final

![Done](https://img.shields.io/badge/6-Implemented-16a34a?style=for-the-badge) ![Changed](https://img.shields.io/badge/4-Implemented_with_changes-d97706?style=for-the-badge) ![Pending](https://img.shields.io/badge/0-Pending-16a34a?style=for-the-badge)

```mermaid
pie showData title Functional requirements (10)
    "Implemented" : 6
    "Implemented with changes" : 4
    "Pending" : 0
```

| ID | Requirement | Status |
|---|---|---|
| FR-1 | Login, roles, exit after 3 failures | ![Done](https://img.shields.io/badge/-DONE-16a34a?style=flat-square) |
| FR-2 | Product add, update, delete | ![Done](https://img.shields.io/badge/-DONE-16a34a?style=flat-square) |
| FR-3 | View products with low-stock flag (supplier name added) | ![Done](https://img.shields.io/badge/-DONE_+-16a34a?style=flat-square) |
| FR-4 | Search (price search added) | ![Done](https://img.shields.io/badge/-DONE_+-16a34a?style=flat-square) |
| FR-5 | Stock In (supplier typed as a name; Staff also allowed) | ![Changed](https://img.shields.io/badge/-CHANGED-d97706?style=flat-square) |
| FR-6 | Stock Out (sale total shown on screen, not stored) | ![Changed](https://img.shields.io/badge/-CHANGED-d97706?style=flat-square) |
| FR-7 | Supplier management | ![Done](https://img.shields.io/badge/-DONE-16a34a?style=flat-square) |
| FR-8 | Transaction history (no product ID, unit price or total in record) | ![Changed](https://img.shields.io/badge/-CHANGED-d97706?style=flat-square) |
| FR-9 | Reports (configurable, margin added) | ![Done](https://img.shields.io/badge/-DONE_+-16a34a?style=flat-square) |
| FR-10 | Persistence (read/write on demand) | ![Changed](https://img.shields.io/badge/-CHANGED-d97706?style=flat-square) |

### What changed from the proposal

| Area | Proposal | Final |
|---|---|---|
| Data loading | Load into arrays at start-up | Read and write files on demand |
| Data folder | `data/` folder | Working folder |
| Transaction record | Product ID, unit price, total | Product name, supplier name, quantity |
| Sale total | Logged with the sale | Displayed on screen only |
| Date format | `DD-MM-YYYY HH:MM` | `YYYY-MM-DD HH:MM:SS` |
| Stock In access | Admin only | Admin and Staff |
| Menu | 8 options | 9 options (added Transactions menu) |
| Portability | Windows, Linux, macOS | Windows only |

### What we added beyond the proposal

![Search](https://img.shields.io/badge/Price_search-0284c7?style=flat-square) ![Menu](https://img.shields.io/badge/Transactions_menu-7c3aed?style=flat-square) ![Margin](https://img.shields.io/badge/Retail_value_and_margin-0d9488?style=flat-square) ![Threshold](https://img.shields.io/badge/Custom_thresholds-d97706?style=flat-square) ![Supplier](https://img.shields.io/badge/Supplier_ID_validation-4f46e5?style=flat-square) ![Name](https://img.shields.io/badge/Supplier_name_in_product_list-0891b2?style=flat-square) ![Overflow](https://img.shields.io/badge/Overflow_checks-e11d48?style=flat-square)

---

## Limitations and Next Steps

> Stock Out reduces inventory and logs `SALE` transactions. The sale total is displayed but is not saved, because the transaction record has no price or total field.

| Known limitation | Impact |
|---|---|
| Windows-only (`windows.h`, `conio.h`) | Will not build on Linux or macOS |
| Hard-coded plain-text passwords, shown as a hint on login | Fine for a demo, not for real use |
| Transactions store names, not IDs, and have no price or total | Renames are not reflected in old records; sale value cannot be reported later |
| Manual quantity edits (Update Product) are not logged | Gap in the audit trail |
| Deleting a supplier does not check linked products | Products may point to a missing supplier (shown as "Unknown") |
| Stock is updated before the transaction is written | If the log write fails, the user is warned, but the log entry is missing |
| Menus call each other recursively | Call stack grows in long sessions |

```mermaid
flowchart LR
    A[1. Add product ID,<br/>unit price, total to transactions] --> B[2. Protect suppliers<br/>still in use]
    B --> C[3. Log manual<br/>quantity edits]
    C --> D[4. Hash passwords]
    D --> E[5. Make code portable<br/>and loop-based]

    classDef n fill:#0d9488,stroke:#115e59,color:#fff
    class A,B,C,D,E n
```

---

## Build and Run

**Requirements:** Windows and GCC (MinGW-w64) with C99.

```bash
gcc main.c -o ims.exe
ims.exe
```

Run it from the folder where the `.dat` files should be created.

**Quick demo (admin):** add a supplier, add a product, Stock In, Stock Out, View Products, then check Transactions (All, Purchases, Sales) and Reports.

---

## C Concepts Demonstrated

![struct](https://img.shields.io/badge/structs_and_typedef-4f46e5?style=flat-square) ![enum](https://img.shields.io/badge/enums-0d9488?style=flat-square) ![pointers](https://img.shields.io/badge/pointers-0284c7?style=flat-square) ![files](https://img.shields.io/badge/binary_file_I/O-d97706?style=flat-square) ![memory](https://img.shields.io/badge/dynamic_memory-e11d48?style=flat-square) ![bits](https://img.shields.io/badge/bitwise_operators-7c3aed?style=flat-square) ![strings](https://img.shields.io/badge/string_functions-16a34a?style=flat-square) ![time](https://img.shields.io/badge/time_functions-0891b2?style=flat-square) ![errors](https://img.shields.io/badge/error_handling-be123c?style=flat-square)

---

<div align="center">

*Inventory Management System · SE 133 · Group 02 · Daffodil International University*

</div>
