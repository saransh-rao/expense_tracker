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

    // Helper methods for clean input and calculations
    double calculateTotalExpenses() const;
    int readInt(const string& prompt) const;
    double readDouble(const string& prompt, bool allowZero = false) const;
    string readNonEmptyLine(const string& prompt) const;
    bool isValidDateFormat(const string& date) const;
    string selectCategory() const;

public:
    ExpenseTracker();

    void displayDashboard() const;
    void addExpense();
    void viewAllExpenses() const;
    void manageIncome();
};

#endif