#include "Account.h"

int Account::accountCounter_ = 1000; // чтобы номера выглядели “банковскими”

Account::Account()
    : number_(++accountCounter_), ownerClientId_(0), balance_(0.0),
      type_(AccountType::Checking), active_(true) {}

Account::Account(int ownerClientId, AccountType type, Date openDate)
    : number_(++accountCounter_), ownerClientId_(ownerClientId), balance_(0.0),
      type_(type), openDate_(openDate), active_(true) {}

int Account::getNumber() const { return number_; }
int Account::getOwnerClientId() const { return ownerClientId_; }
double Account::getBalance() const { return balance_; }
AccountType Account::getType() const { return type_; }
Date Account::getOpenDate() const { return openDate_; }
bool Account::isActive() const { return active_; }

std::string Account::typeToString() const {
    return (type_ == AccountType::Checking) ? "Checking" : "Savings";
}

bool Account::deposit(double amount) {
    if (!active_ || amount <= 0) return false;
    balance_ += amount;
    return true;
}

bool Account::withdraw(double amount) {
    if (!active_ || amount <= 0) return false;
    if (balance_ < amount) return false;
    balance_ -= amount;
    return true;
}

bool Account::transferTo(Account& to, double amount) {
    if (!active_ || !to.active_) return false;
    if (amount <= 0) return false;
    if (balance_ < amount) return false;

    balance_ -= amount;
    to.balance_ += amount;
    return true;
}

bool Account::closeIfZero() {
    if (!active_) return false;
    if (balance_ != 0.0) return false;
    active_ = false;
    return true;
}

void Account::deactivate() { active_ = false; }
void Account::activate() { active_ = true; }

int Account::getAccountCounter() {
    return accountCounter_;
}