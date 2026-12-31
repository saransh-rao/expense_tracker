#include "ExpenseTracker.h"

#include <algorithm>
#include <cctype>
#include <cmath>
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
        size_t start = line.find_first_not_of(" \t\r\n");
        if (start != string::npos) {
            size_t end = line.find_last_not_of(" \t\r\n");
            return line.substr(start, end - start + 1);
        }
        cout << "Input cannot be empty. Please try again.\n";
    }
}

string ExpenseTracker::toLower(const string& text) const {
    string result = text;
    for (char& ch : result) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return result;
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

void ExpenseTracker::displayExpensesTable(const vector<Expense>& list) const {
    if (list.empty()) {
        cout << "No matching expenses found.\n";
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
    for (const auto& exp : list) {
        cout << left
             << setw(6)  << exp.getId()
             << setw(13) << exp.getDate()
             << setw(16) << exp.getCategory()
             << right << setw(14) << exp.getAmount()
             << "   " << left << exp.getDescription() << "\n";
    }
    cout << string(72, '-') << "\n";
    cout << "Total shown: " << list.size() << " expense(s)\n";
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
    cout << "\n--- View All Expenses ---\n";

    if (expenses.empty()) {
        cout << "No expenses recorded yet.\n";
        return;
    }

    cout << "Sort options:\n";
    cout << "  1. Default Order (Transaction ID)\n";
    cout << "  2. Amount (High to Low)\n";
    cout << "  3. Amount (Low to High)\n";
    cout << "  4. Date (Newest First)\n";
    cout << "  0. Back to Main Menu\n";

    int choice = readInt("Choose sort option: ");
    if (choice == 0) {
        return;
    }

    // Work on a temporary copy so the original vector order stays unchanged
    vector<Expense> sortedExpenses = expenses;
    string title;

    switch (choice) {
        case 1:
            title = "All Expenses (Default Order - ID)";
            break;
        case 2:
            sort(sortedExpenses.begin(), sortedExpenses.end(),
                 [](const Expense& a, const Expense& b) {
                     if (a.getAmount() != b.getAmount()) {
                         return a.getAmount() > b.getAmount();
                     }
                     return a.getId() < b.getId();
                 });
            title = "All Expenses (Amount: High to Low)";
            break;
        case 3:
            sort(sortedExpenses.begin(), sortedExpenses.end(),
                 [](const Expense& a, const Expense& b) {
                     if (a.getAmount() != b.getAmount()) {
                         return a.getAmount() < b.getAmount();
                     }
                     return a.getId() < b.getId();
                 });
            title = "All Expenses (Amount: Low to High)";
            break;
        case 4:
            sort(sortedExpenses.begin(), sortedExpenses.end(),
                 [](const Expense& a, const Expense& b) {
                     if (a.getDate() != b.getDate()) {
                         return a.getDate() > b.getDate();
                     }
                     return a.getId() > b.getId();
                 });
            title = "All Expenses (Date: Newest First)";
            break;
        default:
            cout << "Invalid sort option. Returning to main menu.\n";
            return;
    }

    cout << "\n--- " << title << " ---\n";
    displayExpensesTable(sortedExpenses);
}

void ExpenseTracker::searchExpenses() const {
    cout << "\n--- Search Expenses ---\n";

    if (expenses.empty()) {
        cout << "No expenses recorded yet to search.\n";
        return;
    }

    cout << "Search by:\n";
    cout << "  1. Category (case-insensitive)\n";
    cout << "  2. Date (full YYYY-MM-DD or partial YYYY-MM)\n";
    cout << "  3. Amount (exact match)\n";
    cout << "  4. Transaction ID\n";
    cout << "  0. Back to Main Menu\n";

    int choice = readInt("Choose search option: ");
    if (choice == 0) {
        return;
    }

    vector<Expense> results;
    const double EPSILON = 1e-6;

    switch (choice) {
        case 1: {
            cout << "Categories: Food, Travel, Shopping, Education, Entertainment, Other\n";
            string query = toLower(readNonEmptyLine("Enter category to search: "));
            for (const auto& exp : expenses) {
                if (toLower(exp.getCategory()) == query) {
                    results.push_back(exp);
                }
            }
            break;
        }
        case 2: {
            string query = readNonEmptyLine("Enter date or partial date (e.g., 2026-12-26 or 2026-12): ");
            for (const auto& exp : expenses) {
                if (exp.getDate().find(query) != string::npos) {
                    results.push_back(exp);
                }
            }
            break;
        }
        case 3: {
            double targetAmount = readDouble("Enter exact amount to search (Rs.): ");
            for (const auto& exp : expenses) {
                if (fabs(exp.getAmount() - targetAmount) < EPSILON) {
                    results.push_back(exp);
                }
            }
            break;
        }
        case 4: {
            int targetId = readInt("Enter Transaction ID to search: ");
            if (targetId <= 0) {
                cout << "Transaction ID must be a positive number.\n";
                return;
            }
            for (const auto& exp : expenses) {
                if (exp.getId() == targetId) {
                    results.push_back(exp);
                    break;
                }
            }
            break;
        }
        default:
            cout << "Invalid search option. Returning to main menu.\n";
            return;
    }

    cout << "\n--- Search Results ---\n";
    if (results.empty()) {
        cout << "No matching expenses found.\n";
        return;
    }

    displayExpensesTable(results);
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