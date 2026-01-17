#pragma once
#include <vector>
#include <memory>
#include <optional>
#include "Client.h"
#include "PremiumClient.h"
#include "Account.h"
#include "Transaction.h"

class Bank {
private:
    std::vector<std::unique_ptr<Client>> clients_;
    std::vector<Account> accounts_;
    std::vector<Transaction> transactions_;

    Client* findClientPtr(int clientId);
    Account* findAccountPtr(int accountNumber);

    bool clientHasAnyActiveAccounts(int clientId) const;
    bool clientHasAnyAccounts(int clientId) const;

public:
    // --- Клиенты ---
    int addRegularClient(const std::string& firstName, const std::string& lastName,
                         const Address& addr, const Date& regDate);

    int addPremiumClient(const std::string& firstName, const std::string& lastName,
                         const Address& addr, const Date& regDate,
                         int level, double discount);

    bool removeClient(int clientId); // можно только если нет активных счетов
    Client* findClient(int clientId);
    void listClients() const;
    bool editClientName(int clientId, const std::string& firstName, const std::string& lastName);
    bool editClientAddress(int clientId, const Address& addr);

    // --- Счета ---
    std::optional<int> openAccount(int clientId, AccountType type, const Date& openDate);
    bool closeAccount(int accountNumber); // только если баланс 0
    Account* findAccount(int accountNumber);
    void listAccountsOfClient(int clientId) const;
    void listAllAccounts() const;

    // --- Операции ---
    bool deposit(int accountNumber, double amount);
    bool withdraw(int accountNumber, double amount);
    bool transfer(int fromAcc, int toAcc, double amount);

    // --- Отчеты ---
    void printBankInfo() const;
    void printTransactions() const;
    void printStatistics() const;
};