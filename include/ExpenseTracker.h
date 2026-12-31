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

    // Helper methods for clean input, formatting, and calculations
    double calculateTotalExpenses() const;
    int readInt(const string& prompt) const;
    double readDouble(const string& prompt, bool allowZero = false) const;
    string readNonEmptyLine(const string& prompt) const;
    string toLower(const string& text) const;
    bool isValidDateFormat(const string& date) const;
    string selectCategory() const;
    void displayExpensesTable(const vector<Expense>& list) const;

public:
    ExpenseTracker();

    void displayDashboard() const;
    void addExpense();
    void viewAllExpenses() const;
    void searchExpenses() const;
    void manageIncome();
};

#endif