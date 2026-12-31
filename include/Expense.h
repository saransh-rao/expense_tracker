#ifndef EXPENSE_H
#define EXPENSE_H

#include <string>

using namespace std;

class Expense {
private:
    int id;
    double amount;
    string category;
    string date;        // Format: YYYY-MM-DD
    string description;

public:
    Expense(int id, double amount, const string& category,
            const string& date, const string& description);

    // Getters
    int getId() const;
    double getAmount() const;
    string getCategory() const;
    string getDate() const;
    string getDescription() const;

    // Setters
    void setId(int newId);
    void setAmount(double newAmount);
    void setCategory(const string& newCategory);
    void setDate(const string& newDate);
    void setDescription(const string& newDescription);

    // Converts transaction into a pipe-delimited string for file storage
    string serialize() const;
};

#endif