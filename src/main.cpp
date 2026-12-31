#include <iostream>
#include <sstream>
#include <string>
#include "ExpenseTracker.h"

using namespace std;

int getMenuChoice() {
    string line;
    int choice;
    char extra;

    while (true) {
        cout << "Enter your choice: ";
        if (!getline(cin, line)) {
            return 0;
        }
        stringstream ss(line);
        if ((ss >> choice) && !(ss >> extra)) {
            return choice;
        }
        cout << "Invalid input. Please enter a menu number.\n";
    }
}

int main() {
    ExpenseTracker tracker;
    int choice = -1;

    do {
        tracker.displayDashboard();
        cout << "1. Add Expense\n";
        cout << "2. View All Expenses\n";
        cout << "3. Search Expenses\n";
        cout << "4. Update Expense\n";
        cout << "5. Delete Expense\n";
        cout << "6. Category-wise Analysis\n";
        cout << "7. Financial Summary\n";
        cout << "8. Add / Update Income\n";
        cout << "0. Exit\n";
        cout << "--------------------------------------------------\n";

        choice = getMenuChoice();

        switch (choice) {
            case 1:
                tracker.addExpense();
                break;
            case 2:
                tracker.viewAllExpenses();
                break;
            case 3:
                tracker.searchExpenses();
                break;
            case 4:
                tracker.updateExpense();
                break;
            case 5:
                tracker.deleteExpense();
                break;
            case 6:
                tracker.showCategoryAnalysis();
                break;
            case 7:
                tracker.showFinancialSummary();
                break;
            case 8:
                tracker.manageIncome();
                break;
            case 0:
                if (tracker.saveToFile()) {
                    cout << "\nData saved to finance_data.txt. Goodbye!\n";
                } else {
                    cout << "\nCould not save data to finance_data.txt. Goodbye!\n";
                }
                break;
            default:
                cout << "\nInvalid option. Please choose between 0 and 8.\n";
                break;
        }
    } while (choice != 0);

    return 0;
}