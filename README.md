# Personal Expense Tracker (C++17)

A menu-driven command-line Personal Expense Tracker built in C++17 using a modular multi-file architecture (`include/` and `src/`). It supports full CRUD operations, live balance tracking, non-destructive sorting, multi-criteria searching, category-wise spending analytics, financial summaries, and persistent local file storage.

## Key Features

- **Live Dashboard & Income Management:** Displays Total Income, Total Expenses, and Remaining Balance (`Rs.`) above every menu prompt, with options to add to or overwrite total income.
- **Full CRUD Operations:** Add expenses across preset categories (`Food`, `Travel`, `Shopping`, `Education`, `Entertainment`, `Other`), update individual fields while keeping existing values untouched, and delete transactions with `y/n` confirmation.
- **Sorting & Multi-Criteria Search:** View expenses sorted by ID (default), Amount (High–Low / Low–High), or Date (Newest First) without altering stored order. Search by category (case-insensitive), full/partial date (`YYYY-MM-DD` / `YYYY-MM`), exact amount (floating-point safe), or Transaction ID.
- **Category-wise Analysis & Financial Summary:** Displays spend and percentage share across all six categories (including zero-spend categories), plus transaction count, average expense, and highest expense details.
- **Persistent Storage (`fstream`):** Automatically loads saved data on startup and auto-saves changes after every add, update, delete, or income change using a sanitized pipe-delimited format (`finance_data.txt`).
- **Hardened Input Validation:** Line-based parsing (`getline` + `stringstream`), calendar-aware date validation (including leap years), finite positive amount checks, delimiter sanitization (`|` → `/`), and `try-catch` recovery for malformed file lines.

## Tech Stack & C++ Concepts Used

- **Language & Standard:** C++17 (`g++` with `-Wall -Wextra`)
- **Build Automation:** GNU Make (`Makefile`)
- **Object-Oriented Programming:** Encapsulation across `Expense` and `ExpenseTracker`, header guards, `const`-correct methods, multi-file `.h`/`.cpp` separation
- **STL Containers & Algorithms:** `vector`, `map`, `sort`, `find_if`, `max_element`, iterators, and lambda comparators
- **Modern C++ & Standard Library:** Structured bindings, `fstream` (`ifstream`/`ofstream`), `stringstream` / `ostringstream`, `iomanip` formatted tables, `cmath` (`fabs`, `isfinite`), and `try-catch` exception handling

## Project Structure

```text
expense_tracker/
├── .gitignore
├── Makefile
├── README.md
├── assets/
│   ├── dashboard-expenses.png
│   ├── analytics-summary.png
│   └── search-crud.png
├── include/
│   ├── Expense.h
│   └── ExpenseTracker.h
└── src/
    ├── Expense.cpp
    ├── ExpenseTracker.cpp
    └── main.cpp
```

> `finance_data.txt` is generated automatically in the project root on first save and excluded from version control via `.gitignore`.

## How to Build & Run

### Prerequisites
- A C++17-compatible compiler (`g++`)
- `make` (optional; direct `g++` command provided below)

### Clone the Repository
```bash
git clone [https://github.com/saransh-rao/expense_tracker.git](https://github.com/saransh-rao/expense_tracker.git)
cd expense_tracker
```

### Option 1: Using `make` (Recommended)
```bash
make        # Compile the program into ./app
make run    # Build (if needed) and launch the tracker
make clean  # Remove the compiled executable and .o files
```

### Option 2: Direct `g++` Fallback
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o app && ./app
```

## Project Preview

### Live Dashboard & Expense Table
![Live Dashboard and Expense Table](assets/dashboard_expenses.png)

### Category-wise Analysis & Financial Summary
![Category-wise Analysis and Financial Summary](assets/analytics_summary.png)

### Multi-Criteria Search & CRUD Flow
![Multi-Criteria Search and CRUD Flow](assets/search_crud.png)

## Development Roadmap

Built incrementally across 6 version-controlled stages:
1. Core `Expense` model, live dashboard, income tracking, and menu flow
2. Non-destructive sorting and multi-criteria search
3. Update/delete CRUD operations and hardened input validation
4. Category-wise spending analysis and financial summary
5. Persistent file handling (`fstream`) with auto-save and auto-load
6. `Makefile` build automation, `README.md`, screenshots, and GitHub release