#include "Expense.h"

#include <iomanip>
#include <sstream>

Expense::Expense(int id, double amount, const string& category,
                 const string& date, const string& description)
    : id(id), amount(amount), category(category),
      date(date), description(description) {}

// Getters
int Expense::getId() const { return id; }
double Expense::getAmount() const { return amount; }
string Expense::getCategory() const { return category; }
string Expense::getDate() const { return date; }
string Expense::getDescription() const { return description; }

// Setters
void Expense::setId(int newId) { id = newId; }
void Expense::setAmount(double newAmount) { amount = newAmount; }
void Expense::setCategory(const string& newCategory) { category = newCategory; }
void Expense::setDate(const string& newDate) { date = newDate; }
void Expense::setDescription(const string& newDescription) { description = newDescription; }

string Expense::serialize() const {
    ostringstream oss;
    oss << fixed << setprecision(2);
    oss << "EXPENSE|" << id
        << "|" << amount
        << "|" << category
        << "|" << date
        << "|" << description;
    return oss.str();
}