#include "ExpenseTracker.h"

#include <cctype>
#include <iomanip>
#include <iostream>
#include <sstream>

ExpenseTracker::ExpenseTracker() : totalIncome(0.0), nextId(1) {}

double ExpenseTracker::calculateTotalExpenses() const {
    double total = 0.0;
    for (const auto& exp : expenses) {
        total += exp.getAmount();
    }
    return total;
}

int ExpenseTracker::readInt(const string& prompt) const {
    string line;
    int value;
    char extra;

    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            return 0;
        }
        stringstream ss(line);
        if ((ss >> value) && !(ss >> extra)) {
            return value;
        }
        cout << "Invalid input. Please enter a valid whole number.\n";
    }
}

double ExpenseTracker::readDouble(const string& prompt, bool allowZero) const {
    string line;
    double value;
    char extra;

    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            return 0.0;
        }
        stringstream ss(line);
        if ((ss >> value) && !(ss >> extra)) {
            if (allowZero && value >= 0.0) {
                return value;
            }
            if (!allowZero && value > 0.0) {
                return value;
            }
        }
        if (allowZero) {
            cout << "Invalid amount. Please enter a number 0 or greater.\n";
        } else {
            cout << "Invalid amount. Please enter a positive number.\n";
        }
    }
}

string ExpenseTracker::readNonEmptyLine(const string& prompt) const {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            return "";
        }
        if (line.find_first_not_of(" \t\r\n") != string::npos) {
            return line;
        }
        cout << "Input cannot be empty. Please try again.\n";
    }
}

bool ExpenseTracker::isValidDateFormat(const string& date) const {
    if (date.length() != 10 || date[4] != '-' || date[7] != '-') {
        return false;
    }
    for (int i = 0; i < 10; ++i) {
        if (i == 4 || i == 7) {
            continue;
        }
        if (!isdigit(static_cast<unsigned char>(date[i]))) {
            return false;
        }
    }

    int month = stoi(date.substr(5, 2));
    int day = stoi(date.substr(8, 2));

    return (month >= 1 && month <= 12 && day >= 1 && day <= 31);
}

string ExpenseTracker::selectCategory() const {
    const vector<string> categories = {
        "Food",
        "Travel",
        "Shopping",
        "Education",
        "Entertainment",
        "Other"
    };

    cout << "\nSelect Category:\n";
    for (size_t i = 0; i < categories.size(); ++i) {
        cout << "  " << (i + 1) << ". " << categories[i] << "\n";
    }

    while (true) {
        int choice = readInt("Enter category choice (1-6): ");
        if (choice >= 1 && choice <= static_cast<int>(categories.size())) {
            return categories[choice - 1];
        }
        cout << "Please select a number between 1 and 6.\n";
    }
}

void ExpenseTracker::displayDashboard() const {
    double totalExpenses = calculateTotalExpenses();
    double remainingBalance = totalIncome - totalExpenses;

    cout << "\n==================================================\n";
    cout << "       PERSONAL EXPENSE TRACKER - DASHBOARD       \n";
    cout << "==================================================\n";
    cout << fixed << setprecision(2);
    cout << left << setw(20) << "Total Income"      << ": Rs. " << totalIncome << "\n";
    cout << left << setw(20) << "Total Expenses"    << ": Rs. " << totalExpenses << "\n";
    cout << left << setw(20) << "Remaining Balance" << ": Rs. " << remainingBalance << "\n";
    cout << "==================================================\n";
}

void ExpenseTracker::addExpense() {
    cout << "\n--- Add New Expense ---\n";

    double amount = readDouble("Enter amount (Rs.): ");
    string category = selectCategory();

    string date;
    while (true) {
        date = readNonEmptyLine("Enter date (YYYY-MM-DD): ");
        if (isValidDateFormat(date)) {
            break;
        }
        cout << "Invalid format. Please use YYYY-MM-DD (e.g., 2026-12-31).\n";
    }

    string description = readNonEmptyLine("Enter description: ");

    Expense newExpense(nextId, amount, category, date, description);
    expenses.push_back(newExpense);

    cout << "\nExpense added successfully! (ID: " << nextId << ")\n";
    nextId++;
}

void ExpenseTracker::viewAllExpenses() const {
    cout << "\n--- All Recorded Expenses ---\n";

    if (expenses.empty()) {
        cout << "No expenses recorded yet.\n";
        return;
    }

    cout << "\n"
         << left
         << setw(6)  << "ID"
         << setw(13) << "Date"
         << setw(16) << "Category"
         << right << setw(14) << "Amount (Rs.)"
         << "   " << left << "Description" << "\n";
    cout << string(72, '-') << "\n";

    cout << fixed << setprecision(2);
    for (const auto& exp : expenses) {
        cout << left
             << setw(6)  << exp.getId()
             << setw(13) << exp.getDate()
             << setw(16) << exp.getCategory()
             << right << setw(14) << exp.getAmount()
             << "   " << left << exp.getDescription() << "\n";
    }
    cout << string(72, '-') << "\n";
}

void ExpenseTracker::manageIncome() {
    cout << "\n--- Add / Update Income ---\n";
    cout << fixed << setprecision(2);
    cout << "Current Total Income: Rs. " << totalIncome << "\n\n";
    cout << "1. Add to Current Income\n";
    cout << "2. Set / Overwrite Total Income\n";
    cout << "0. Back to Main Menu\n";

    int choice = readInt("Choose an option: ");

    if (choice == 1) {
        double extraIncome = readDouble("Enter income amount to add (Rs.): ");
        totalIncome += extraIncome;
        cout << "Income updated! New Total Income: Rs. " << totalIncome << "\n";
    } else if (choice == 2) {
        double newIncome = readDouble("Enter new total income (Rs.): ", true);
        totalIncome = newIncome;
        cout << "Total income set to Rs. " << totalIncome << "\n";
    } else if (choice == 0) {
        return;
    } else {
        cout << "Invalid option. Returning to main menu.\n";
    }
}