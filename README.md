# Inventory Management System (IMS) in C

A console-based Inventory Management System developed in standard C (C99) for **SE 133: Software Development Capstone Project** (Group 02, Daffodil International University).

## Features

- **Role-Based Authentication**: Masked password login (`*`) with a 3-attempt limit and role-based access control (`Administrator`, `Store Staff`, `Management`).
- **Product Management**: Add, update, delete (with confirmation), view all products with low-stock indicators (`*`), filter by supplier ID, and search by exact ID or partial case-insensitive name.
- **Stock In & Stock Out**: Record incoming shipments (`'P'` purchase) and sales (`'S'` sale) with automatic stock updates and oversell prevention.
- **Supplier Management**: Add, update, delete, and view suppliers linked to products.
- **Append-Only Transaction Audit Trail**: Sequential transaction IDs with `DD-MM-YYYY HH:MM` timestamps.
- **Reports**: Total stock value (cost & retail), low-stock items (configurable threshold, default `10`), and recent transactions (newest first).
- **Binary File Persistence**: Fixed-size struct storage in `data/products.dat`, `data/suppliers.dat`, and `data/transactions.dat`.
- **Single-Keypress Menus & Input Validation**: Instant menu navigation without pressing Enter and safe input re-prompting on invalid entries.

## Default Login Credentials

| Role | Username | Password | Access |
| --- | --- | --- | --- |
| Administrator | `admin` / `admin2` / `superadmin` | `admin123` / `admin456` / `super123` | Full access |
| Store Staff | `staff` / `staff1` / `staff2` | `staff123` / `staff111` / `staff222` | View, Search, Stock Out |
| Management | `manager` / `manager1` / `manager2` | `manager123` / `mgr111` / `mgr222` | View, Search, Reports |

## Project Structure

```text
├── include/          # Modular header files
├── src/              # C99 source modules
├── tests/            # Automated unit & integration tests
├── build.bat         # Windows GCC build script
├── Makefile          # Cross-platform build & test targets
└── README.md
```

## Build & Run

### Windows (MinGW / GCC)

```bat
build.bat
ims.exe
```

### Linux / macOS

```bash
make
./ims
```

## Run Automated Tests

```bash
gcc -std=c99 -Wall -Wextra -Iinclude tests/test_ims.c src/ui.c src/storage.c src/auth.c src/products.c src/suppliers.c src/transactions.c src/reports.c -o test_ims
./test_ims
```
