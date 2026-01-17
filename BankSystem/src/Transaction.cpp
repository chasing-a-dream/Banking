#include "Transaction.h"
#include <utility>

int Transaction::transactionCounter_ = 0;

Transaction::Transaction(int fromAcc, int toAcc, double amount, std::string dateTime, TransactionType type)
    : id_(++transactionCounter_), fromAccount_(fromAcc), toAccount_(toAcc),
      amount_(amount), dateTime_(std::move(dateTime)), type_(type) {}

int Transaction::getId() const { return id_; }
int Transaction::getFromAccount() const { return fromAccount_; }
int Transaction::getToAccount() const { return toAccount_; }
double Transaction::getAmount() const { return amount_; }
std::string Transaction::getDateTime() const { return dateTime_; }
TransactionType Transaction::getType() const { return type_; }

std::string Transaction::typeToString() const {
    switch (type_) {
        case TransactionType::Deposit: return "Deposit";
        case TransactionType::Withdraw: return "Withdraw";
        case TransactionType::Transfer: return "Transfer";
    }
    return "Unknown";
}