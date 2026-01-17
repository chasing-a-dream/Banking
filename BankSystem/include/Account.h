#pragma once
#include <string>
#include "Date.h"

enum class AccountType {
    Checking,   // расчетный
    Savings     // сберегательный
};

class Account {
private:
    int number_;
    int ownerClientId_;
    double balance_;
    AccountType type_;
    Date openDate_;
    bool active_;

    static int accountCounter_;

public:
    Account();
    Account(int ownerClientId, AccountType type, Date openDate);

    int getNumber() const;
    int getOwnerClientId() const;
    double getBalance() const;
    AccountType getType() const;
    Date getOpenDate() const;
    bool isActive() const;

    std::string typeToString() const;

    bool deposit(double amount);
    bool withdraw(double amount);
    bool transferTo(Account& to, double amount);

    bool closeIfZero();   // закрыть если баланс 0
    void deactivate();    
    void activate();

    static int getAccountCounter();
};