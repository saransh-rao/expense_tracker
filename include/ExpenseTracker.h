#ifndef EXPENSE_TRACKER_H
#define EXPENSE_TRACKER_H

#include <string>
#include <vector>
#include "Expense.h"

using namespace std;

class ExpenseTracker {
private:
    vector<Expense> expenses;
    double totalIncome;
    int nextId;
    const string dataFile = "finance_data.txt";

    // Helper methods for clean input, sanitization, validation, formatting, and calculations
    double calculateTotalExpenses() const;
    string trim(const string& text) const;
    string sanitize(const string& text) const;
    string toLower(const string& text) const;
    int readInt(const string& prompt) const;
    double readDouble(const string& prompt, bool allowZero = false) const;
    double readOptionalDouble(const string& prompt, double currentValue) const;
    string readString(const string& prompt) const;
    string readOptionalLine(const string& prompt, const string& currentValue) const;
    bool readConfirmation(const string& prompt) const;
    bool isValidDateFormat(const string& date) const;
    string selectCategory(bool allowKeepCurrent = false,
                          const string& currentCategory = "") const;
    void displayExpensesTable(const vector<Expense>& list) const;

    // Persistence helper
    void loadFromFile();

public:
    ExpenseTracker();

    bool saveToFile() const;
    void displayDashboard() const;
    void addExpense();
    void viewAllExpenses() const;
    void searchExpenses() const;
    void updateExpense();
    void deleteExpense();
    void showCategoryAnalysis() const;
    void showFinancialSummary() const;
    void manageIncome();
};

#endif