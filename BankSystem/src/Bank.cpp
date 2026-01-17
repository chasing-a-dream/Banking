#include "Bank.h"
#include "Utils.h"
#include <iostream>
#include <iomanip>

Client* Bank::findClientPtr(int clientId) {
    for (auto& c : clients_) {
        if (c->getId() == clientId) return c.get();
    }
    return nullptr;
}

Account* Bank::findAccountPtr(int accountNumber) {
    for (auto& a : accounts_) {
        if (a.getNumber() == accountNumber) return &a;
    }
    return nullptr;
}

bool Bank::clientHasAnyActiveAccounts(int clientId) const {
    for (const auto& a : accounts_) {
        if (a.getOwnerClientId() == clientId && a.isActive()) return true;
    }
    return false;
}

bool Bank::clientHasAnyAccounts(int clientId) const {
    for (const auto& a : accounts_) {
        if (a.getOwnerClientId() == clientId) return true;
    }
    return false;
}

// --- Клиенты ---
int Bank::addRegularClient(const std::string& firstName, const std::string& lastName,
                           const Address& addr, const Date& regDate) {
    clients_.push_back(std::make_unique<Client>(firstName, lastName, addr, regDate));
    return clients_.back()->getId();
}

int Bank::addPremiumClient(const std::string& firstName, const std::string& lastName,
                           const Address& addr, const Date& regDate,
                           int level, double discount) {
    clients_.push_back(std::make_unique<PremiumClient>(firstName, lastName, addr, regDate, level, discount));
    return clients_.back()->getId();
}

bool Bank::removeClient(int clientId) {
    // Разрешаем удаление только если нет активных счетов
    if (clientHasAnyActiveAccounts(clientId)) return false;

    for (size_t i = 0; i < clients_.size(); ++i) {
        if (clients_[i]->getId() == clientId) {
            clients_.erase(clients_.begin() + i);
            return true;
        }
    }
    return false;
}

Client* Bank::findClient(int clientId) {
    return findClientPtr(clientId);
}

void Bank::listClients() const {
    if (clients_.empty()) {
        std::cout << "No clients.\n";
        return;
    }
    for (const auto& c : clients_) {
        c->printInfo();
        std::cout << "------------------------\n";
    }
}

bool Bank::editClientName(int clientId, const std::string& firstName, const std::string& lastName) {
    Client* c = findClientPtr(clientId);
    if (!c) return false;
    c->setFirstName(firstName);
    c->setLastName(lastName);
    return true;
}

bool Bank::editClientAddress(int clientId, const Address& addr) {
    Client* c = findClientPtr(clientId);
    if (!c) return false;
    c->setAddress(addr);
    return true;
}

// --- Счета ---
std::optional<int> Bank::openAccount(int clientId, AccountType type, const Date& openDate) {
    Client* c = findClientPtr(clientId);
    if (!c) return std::nullopt;

    accounts_.push_back(Account(clientId, type, openDate));
    return accounts_.back().getNumber();
}

bool Bank::closeAccount(int accountNumber) {
    Account* a = findAccountPtr(accountNumber);
    if (!a) return false;
    return a->closeIfZero();
}

Account* Bank::findAccount(int accountNumber) {
    return findAccountPtr(accountNumber);
}

void Bank::listAccountsOfClient(int clientId) const {
    bool any = false;
    for (const auto& a : accounts_) {
        if (a.getOwnerClientId() == clientId) {
            any = true;
            std::cout << "Account #" << a.getNumber()
                      << " | type=" << a.typeToString()
                      << " | balance=" << std::fixed << std::setprecision(2) << a.getBalance()
                      << " | status=" << (a.isActive() ? "ACTIVE" : "CLOSED")
                      << " | open=" << a.getOpenDate().toString()
                      << "\n";
        }
    }
    if (!any) std::cout << "No accounts for this client.\n";
}

void Bank::listAllAccounts() const {
    if (accounts_.empty()) {
        std::cout << "No accounts.\n";
        return;
    }
    for (const auto& a : accounts_) {
        std::cout << "Account #" << a.getNumber()
                  << " | clientId=" << a.getOwnerClientId()
                  << " | type=" << a.typeToString()
                  << " | balance=" << std::fixed << std::setprecision(2) << a.getBalance()
                  << " | " << (a.isActive() ? "ACTIVE" : "CLOSED")
                  << "\n";
    }
}

// --- Операции ---
bool Bank::deposit(int accountNumber, double amount) {
    Account* a = findAccountPtr(accountNumber);
    if (!a) return false;
    if (!a->deposit(amount)) return false;

    transactions_.emplace_back(-1, accountNumber, amount, Utils::nowDateTimeString(), TransactionType::Deposit);
    return true;
}

bool Bank::withdraw(int accountNumber, double amount) {
    Account* a = findAccountPtr(accountNumber);
    if (!a) return false;
    if (!a->withdraw(amount)) return false;

    transactions_.emplace_back(accountNumber, -1, amount, Utils::nowDateTimeString(), TransactionType::Withdraw);
    return true;
}

bool Bank::transfer(int fromAcc, int toAcc, double amount) {
    if (fromAcc == toAcc) return false;

    Account* from = findAccountPtr(fromAcc);
    Account* to = findAccountPtr(toAcc);
    if (!from || !to) return false;

    if (!from->transferTo(*to, amount)) return false;

    transactions_.emplace_back(fromAcc, toAcc, amount, Utils::nowDateTimeString(), TransactionType::Transfer);
    return true;
}

// --- Отчеты ---
void Bank::printBankInfo() const {
    std::cout << "=== BANK INFO ===\n";
    std::cout << "Clients: " << clients_.size() << "\n";
    std::cout << "Accounts: " << accounts_.size() << "\n";
    std::cout << "Transactions: " << transactions_.size() << "\n";
}

void Bank::printTransactions() const {
    if (transactions_.empty()) {
        std::cout << "No transactions.\n";
        return;
    }

    for (const auto& t : transactions_) {
        std::cout << "#" << t.getId()
                  << " [" << t.typeToString() << "] "
                  << " amount=" << std::fixed << std::setprecision(2) << t.getAmount()
                  << " | from=" << t.getFromAccount()
                  << " | to=" << t.getToAccount()
                  << " | time=" << t.getDateTime()
                  << "\n";
    }
}

void Bank::printStatistics() const {
    int activeAcc = 0;
    int closedAcc = 0;
    for (const auto& a : accounts_) {
        if (a.isActive()) activeAcc++;
        else closedAcc++;
    }

    int activeClients = 0;
    for (const auto& c : clients_) {
        if (clientHasAnyActiveAccounts(c->getId())) activeClients++;
    }

    std::cout << "=== STATISTICS ===\n";
    std::cout << "Active clients (have active accounts): " << activeClients << "\n";
    std::cout << "Accounts active: " << activeAcc << "\n";
    std::cout << "Accounts closed: " << closedAcc << "\n";
}