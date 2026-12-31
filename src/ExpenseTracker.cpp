#include "ExpenseTracker.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <exception>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>

ExpenseTracker::ExpenseTracker() : totalIncome(0.0), nextId(1) {
    loadFromFile();
}

double ExpenseTracker::calculateTotalExpenses() const {
    double total = 0.0;
    for (const auto& exp : expenses) {
        total += exp.getAmount();
    }
    return total;
}

string ExpenseTracker::trim(const string& text) const {
    size_t start = text.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        return "";
    }
    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
}

string ExpenseTracker::sanitize(const string& text) const {
    string cleaned = text;
    for (char& ch : cleaned) {
        if (ch == '|') {
            ch = '/';
        }
    }
    return cleaned;
}

string ExpenseTracker::toLower(const string& text) const {
    string result = text;
    for (char& ch : result) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return result;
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
        stringstream ss(trim(line));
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
        stringstream ss(trim(line));
        if ((ss >> value) && !(ss >> extra) && isfinite(value)) {
            if (allowZero && value >= 0.0) {
                return value;
            }
            if (!allowZero && value > 0.0) {
                return value;
            }
        }
        if (allowZero) {
            cout << "Invalid amount. Please enter a valid number 0 or greater.\n";
        } else {
            cout << "Invalid amount. Please enter a valid positive number.\n";
        }
    }
}

double ExpenseTracker::readOptionalDouble(const string& prompt, double currentValue) const {
    string line;
    double value;
    char extra;

    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            return currentValue;
        }

        string trimmed = trim(line);
        if (trimmed.empty()) {
            return currentValue;
        }

        stringstream ss(trimmed);
        if ((ss >> value) && !(ss >> extra) && isfinite(value) && value > 0.0) {
            return value;
        }
        cout << "Invalid amount. Enter a valid positive number, or press Enter to keep Rs. "
             << fixed << setprecision(2) << currentValue << ".\n";
    }
}

string ExpenseTracker::readString(const string& prompt) const {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            return "";
        }
        string cleaned = sanitize(trim(line));
        if (!cleaned.empty()) {
            return cleaned;
        }
        cout << "Input cannot be empty. Please try again.\n";
    }
}

string ExpenseTracker::readOptionalLine(const string& prompt, const string& currentValue) const {
    string line;
    cout << prompt;
    if (!getline(cin, line)) {
        return currentValue;
    }

    string cleaned = sanitize(trim(line));
    return cleaned.empty() ? currentValue : cleaned;
}

bool ExpenseTracker::readConfirmation(const string& prompt) const {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            return false;
        }

        string response = toLower(trim(line));
        if (response == "y" || response == "yes") {
            return true;
        }
        if (response == "n" || response == "no") {
            return false;
        }
        cout << "Invalid input. Please enter 'y' (yes) or 'n' (no).\n";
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

    int year = stoi(date.substr(0, 4));
    int month = stoi(date.substr(5, 2));
    int day = stoi(date.substr(8, 2));

    if (year < 1 || month < 1 || month > 12 || day < 1) {
        return false;
    }

    int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    bool isLeapYear = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    if (isLeapYear) {
        daysInMonth[1] = 29;
    }

    return day <= daysInMonth[month - 1];
}

string ExpenseTracker::selectCategory(bool allowKeepCurrent,
                                      const string& currentCategory) const {
    const vector<string> categories = {
        "Food",
        "Travel",
        "Shopping",
        "Education",
        "Entertainment",
        "Other"
    };

    cout << "\nSelect Category:\n";
    if (allowKeepCurrent) {
        cout << "  0. Keep current (" << currentCategory << ")\n";
    }
    for (size_t i = 0; i < categories.size(); ++i) {
        cout << "  " << (i + 1) << ". " << categories[i] << "\n";
    }

    int minChoice = allowKeepCurrent ? 0 : 1;
    int maxChoice = static_cast<int>(categories.size());
    string prompt = "Enter category choice (" + to_string(minChoice) + "-" +
                    to_string(maxChoice) + "): ";

    while (true) {
        int choice = readInt(prompt);
        if (!cin) {
            return allowKeepCurrent ? currentCategory : "";
        }
        if (allowKeepCurrent && choice == 0) {
            return currentCategory;
        }
        if (choice >= 1 && choice <= maxChoice) {
            return categories[choice - 1];
        }
        cout << "Please select a number between " << minChoice
             << " and " << maxChoice << ".\n";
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

bool ExpenseTracker::saveToFile() const {
    ofstream outFile(dataFile);
    if (!outFile.is_open()) {
        cerr << "Error: Could not open '" << dataFile << "' for saving data.\n";
        return false;
    }

    outFile << fixed << setprecision(2);
    outFile << "INCOME|" << totalIncome << "\n";
    outFile << "NEXT_ID|" << nextId << "\n";

    for (const auto& exp : expenses) {
        outFile << exp.serialize() << "\n";
    }

    outFile.flush();
    if (!outFile) {
        cerr << "Error: Failed while writing data to '" << dataFile << "'.\n";
        return false;
    }

    outFile.close();
    return true;
}

void ExpenseTracker::loadFromFile() {
    ifstream inFile(dataFile);
    if (!inFile.is_open()) {
        // First run: finance_data.txt does not exist yet
        return;
    }

    string line;
    while (getline(inFile, line)) {
        string trimmedLine = trim(line);
        if (trimmedLine.empty()) {
            continue;
        }

        stringstream ss(trimmedLine);
        string type;
        if (!getline(ss, type, '|')) {
            continue;
        }
        type = trim(type);

        try {
            if (type == "INCOME") {
                string incomeStr;
                string extra;
                if (!getline(ss, incomeStr, '|') || getline(ss, extra, '|')) {
                    continue;
                }
                string trimmedIncome = trim(incomeStr);
                if (trimmedIncome.empty()) {
                    continue;
                }
                size_t pos = 0;
                double loadedIncome = stod(trimmedIncome, &pos);
                if (pos == trimmedIncome.size() && isfinite(loadedIncome) && loadedIncome >= 0.0) {
                    totalIncome = loadedIncome;
                }
            } else if (type == "NEXT_ID") {
                string nextIdStr;
                string extra;
                if (!getline(ss, nextIdStr, '|') || getline(ss, extra, '|')) {
                    continue;
                }
                string trimmedNextId = trim(nextIdStr);
                if (trimmedNextId.empty()) {
                    continue;
                }
                size_t pos = 0;
                int loadedNextId = stoi(trimmedNextId, &pos);
                if (pos == trimmedNextId.size() && loadedNextId > nextId) {
                    nextId = loadedNextId;
                }
            } else if (type == "EXPENSE") {
                string idStr, amountStr, category, date, description, extra;
                if (!getline(ss, idStr, '|') ||
                    !getline(ss, amountStr, '|') ||
                    !getline(ss, category, '|') ||
                    !getline(ss, date, '|') ||
                    !getline(ss, description, '|') ||
                    getline(ss, extra, '|')) {
                    continue;
                }

                string trimmedId = trim(idStr);
                string trimmedAmount = trim(amountStr);
                category = trim(category);
                date = trim(date);
                description = trim(description);

                if (trimmedId.empty() || trimmedAmount.empty() ||
                    category.empty() || date.empty() || description.empty()) {
                    continue;
                }

                size_t idPos = 0;
                int id = stoi(trimmedId, &idPos);
                size_t amountPos = 0;
                double amount = stod(trimmedAmount, &amountPos);

                if (idPos != trimmedId.size() || id <= 0 ||
                    amountPos != trimmedAmount.size() || !isfinite(amount) || amount <= 0.0 ||
                    !isValidDateFormat(date)) {
                    continue;
                }

                expenses.emplace_back(id, amount, category, date, description);
                if (id >= nextId) {
                    nextId = id + 1;
                }
            }
        } catch (const exception&) {
            // Skip malformed lines whose numeric fields cannot be parsed
            continue;
        }
    }

    inFile.close();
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
    if (!cin) {
        return;
    }

    string category = selectCategory();
    if (!cin) {
        return;
    }

    string date;
    while (true) {
        date = readString("Enter date (YYYY-MM-DD): ");
        if (!cin) {
            return;
        }
        if (isValidDateFormat(date)) {
            break;
        }
        cout << "Invalid date. Please use a valid calendar date in YYYY-MM-DD format (e.g., 2026-12-31).\n";
    }

    string description = readString("Enter description: ");
    if (!cin) {
        return;
    }

    int addedId = nextId;
    expenses.emplace_back(addedId, amount, category, date, description);
    nextId++;
    saveToFile();

    cout << "\nExpense added successfully! (ID: " << addedId << ")\n";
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
    if (!cin || choice == 0) {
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
    if (!cin || choice == 0) {
        return;
    }

    vector<Expense> results;
    const double EPSILON = 1e-6;

    switch (choice) {
        case 1: {
            cout << "Categories: Food, Travel, Shopping, Education, Entertainment, Other\n";
            string query = toLower(readString("Enter category to search: "));
            if (!cin) {
                return;
            }
            for (const auto& exp : expenses) {
                if (toLower(exp.getCategory()) == query) {
                    results.push_back(exp);
                }
            }
            break;
        }
        case 2: {
            string query = readString("Enter date or partial date (e.g., 2026-12-26 or 2026-12): ");
            if (!cin) {
                return;
            }
            for (const auto& exp : expenses) {
                if (exp.getDate().find(query) != string::npos) {
                    results.push_back(exp);
                }
            }
            break;
        }
        case 3: {
            double targetAmount = readDouble("Enter exact amount to search (Rs.): ");
            if (!cin) {
                return;
            }
            for (const auto& exp : expenses) {
                if (fabs(exp.getAmount() - targetAmount) < EPSILON) {
                    results.push_back(exp);
                }
            }
            break;
        }
        case 4: {
            int targetId = readInt("Enter Transaction ID to search: ");
            if (!cin) {
                return;
            }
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

void ExpenseTracker::updateExpense() {
    cout << "\n--- Update Expense ---\n";

    if (expenses.empty()) {
        cout << "No expenses recorded yet to update.\n";
        return;
    }

    int targetId = readInt("Enter Transaction ID to update (0 to cancel): ");
    if (!cin || targetId == 0) {
        return;
    }
    if (targetId < 0) {
        cout << "Transaction ID must be a positive number.\n";
        return;
    }

    auto it = find_if(expenses.begin(), expenses.end(),
                      [targetId](const Expense& exp) {
                          return exp.getId() == targetId;
                      });

    if (it == expenses.end()) {
        cout << "No expense found with ID " << targetId << ".\n";
        return;
    }

    cout << "\nCurrent Transaction:\n";
    displayExpensesTable({ *it });

    cout << "\nPress Enter to keep the current Amount, Date, or Description (choose 0 to keep Category).\n";

    // 1. Amount (optional; validates positive finite number if entered)
    stringstream amountPrompt;
    amountPrompt << "New amount (Rs.) [Enter to keep " << fixed << setprecision(2)
                 << it->getAmount() << "]: ";
    double newAmount = readOptionalDouble(amountPrompt.str(), it->getAmount());
    if (!cin) {
        return;
    }

    // 2. Category (optional via choice 0)
    string newCategory = selectCategory(true, it->getCategory());
    if (!cin) {
        return;
    }

    // 3. Date (optional; validates real YYYY-MM-DD calendar date if entered)
    string newDate;
    string datePrompt = "New date (YYYY-MM-DD) [Enter to keep " + it->getDate() + "]: ";
    while (true) {
        newDate = readOptionalLine(datePrompt, it->getDate());
        if (!cin) {
            return;
        }
        if (isValidDateFormat(newDate)) {
            break;
        }
        cout << "Invalid date. Use a valid calendar date in YYYY-MM-DD format (e.g., 2026-12-31), "
             << "or press Enter to keep " << it->getDate() << ".\n";
    }

    // 4. Description (optional; sanitized so '|' becomes '/')
    string descPrompt = "New description [Enter to keep \"" + it->getDescription() + "\"]: ";
    string newDescription = readOptionalLine(descPrompt, it->getDescription());
    if (!cin) {
        return;
    }

    const double EPSILON = 1e-6;
    bool changed = (fabs(newAmount - it->getAmount()) >= EPSILON) ||
                   (newCategory != it->getCategory()) ||
                   (newDate != it->getDate()) ||
                   (newDescription != it->getDescription());

    if (!changed) {
        cout << "\nNo changes made to Transaction ID " << targetId << ".\n";
        return;
    }

    it->setAmount(newAmount);
    it->setCategory(newCategory);
    it->setDate(newDate);
    it->setDescription(newDescription);
    saveToFile();

    cout << "\nExpense updated successfully!\n";
    displayExpensesTable({ *it });
}

void ExpenseTracker::deleteExpense() {
    cout << "\n--- Delete Expense ---\n";

    if (expenses.empty()) {
        cout << "No expenses recorded yet to delete.\n";
        return;
    }

    int targetId = readInt("Enter Transaction ID to delete (0 to cancel): ");
    if (!cin || targetId == 0) {
        return;
    }
    if (targetId < 0) {
        cout << "Transaction ID must be a positive number.\n";
        return;
    }

    auto it = find_if(expenses.begin(), expenses.end(),
                      [targetId](const Expense& exp) {
                          return exp.getId() == targetId;
                      });

    if (it == expenses.end()) {
        cout << "No expense found with ID " << targetId << ".\n";
        return;
    }

    cout << "\nTransaction to Delete:\n";
    displayExpensesTable({ *it });

    bool confirmed = readConfirmation("Are you sure you want to delete this expense? (y/n): ");
    if (!confirmed) {
        cout << "Deletion cancelled.\n";
        return;
    }

    expenses.erase(it);
    saveToFile();
    cout << "Expense (ID: " << targetId << ") deleted successfully!\n";
}

void ExpenseTracker::showCategoryAnalysis() const {
    cout << "\n--- Category-wise Spending Analysis ---\n";

    // Pre-seed all 6 categories with 0.0 so each category appears even with no spend
    map<string, double> categoryTotals = {
        { "Food", 0.0 },
        { "Travel", 0.0 },
        { "Shopping", 0.0 },
        { "Education", 0.0 },
        { "Entertainment", 0.0 },
        { "Other", 0.0 }
    };

    double totalSpent = 0.0;
    for (const auto& exp : expenses) {
        categoryTotals[exp.getCategory()] += exp.getAmount();
        totalSpent += exp.getAmount();
    }

    cout << "\n"
         << left << setw(18) << "Category"
         << right << setw(16) << "Amount (Rs.)"
         << setw(14) << "Share (%)" << "\n";
    cout << string(48, '-') << "\n";

    cout << fixed << setprecision(2);
    for (const auto& [category, amount] : categoryTotals) {
        double percentage = (totalSpent > 0.0) ? (amount / totalSpent) * 100.0 : 0.0;
        cout << left << setw(18) << category
             << right << setw(16) << amount
             << setw(13) << percentage << "%\n";
    }

    cout << string(48, '-') << "\n";
    double totalShare = (totalSpent > 0.0) ? 100.0 : 0.0;
    cout << left << setw(18) << "Total"
         << right << setw(16) << totalSpent
         << setw(13) << totalShare << "%\n";
    cout << string(48, '-') << "\n";

    if (totalSpent == 0.0) {
        cout << "No expenses recorded yet.\n";
    }
}

void ExpenseTracker::showFinancialSummary() const {
    double totalExpenses = calculateTotalExpenses();
    double remainingBalance = totalIncome - totalExpenses;

    cout << "\n==================================================\n";
    cout << "                FINANCIAL SUMMARY                 \n";
    cout << "==================================================\n";
    cout << fixed << setprecision(2);
    cout << left << setw(22) << "Total Income"       << ": Rs. " << totalIncome << "\n";
    cout << left << setw(22) << "Total Expenses"     << ": Rs. " << totalExpenses << "\n";
    cout << left << setw(22) << "Remaining Balance"  << ": Rs. " << remainingBalance << "\n";
    cout << left << setw(22) << "Total Transactions" << ": "     << expenses.size() << "\n";
    cout << string(50, '-') << "\n";

    if (expenses.empty()) {
        cout << left << setw(22) << "Average Expense" << ": N/A\n";
        cout << left << setw(22) << "Highest Expense" << ": N/A\n";
    } else {
        double averageExpense = totalExpenses / static_cast<double>(expenses.size());
        auto highestIt = max_element(expenses.begin(), expenses.end(),
                                     [](const Expense& a, const Expense& b) {
                                         return a.getAmount() < b.getAmount();
                                     });

        cout << left << setw(22) << "Average Expense" << ": Rs. " << averageExpense << "\n";
        cout << left << setw(22) << "Highest Expense" << ": Rs. " << highestIt->getAmount() << "\n";
        cout << left << setw(22) << "  Category"      << ": "     << highestIt->getCategory() << "\n";
        cout << left << setw(22) << "  Date"          << ": "     << highestIt->getDate() << "\n";
        cout << left << setw(22) << "  Description"   << ": "     << highestIt->getDescription() << "\n";
    }

    cout << "==================================================\n";
}

void ExpenseTracker::manageIncome() {
    cout << "\n--- Add / Update Income ---\n";
    cout << fixed << setprecision(2);
    cout << "Current Total Income: Rs. " << totalIncome << "\n\n";
    cout << "1. Add to Current Income\n";
    cout << "2. Set / Overwrite Total Income\n";
    cout << "0. Back to Main Menu\n";

    int choice = readInt("Choose an option: ");
    if (!cin || choice == 0) {
        return;
    }

    if (choice == 1) {
        double extraIncome = readDouble("Enter income amount to add (Rs.): ");
        if (!cin) {
            return;
        }
        totalIncome += extraIncome;
        saveToFile();
        cout << "Income updated! New Total Income: Rs. " << totalIncome << "\n";
    } else if (choice == 2) {
        double newIncome = readDouble("Enter new total income (Rs.): ", true);
        if (!cin) {
            return;
        }
        totalIncome = newIncome;
        saveToFile();
        cout << "Total income set to Rs. " << totalIncome << "\n";
    } else {
        cout << "Invalid option. Returning to main menu.\n";
    }
}