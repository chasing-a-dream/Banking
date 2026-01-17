#pragma once
#include <string>

enum class TransactionType {
    Deposit,
    Withdraw,
    Transfer
};

class Transaction {
private:
    int id_;
    int fromAccount_;   // -1 если нет (например депозит)
    int toAccount_;     // -1 если нет (например снятие)
    double amount_;
    std::string dateTime_; // простая строка, чтобы не усложнять
    TransactionType type_;

    static int transactionCounter_;

public:
    Transaction(int fromAcc, int toAcc, double amount, std::string dateTime, TransactionType type);

    int getId() const;
    int getFromAccount() const;
    int getToAccount() const;
    double getAmount() const;
    std::string getDateTime() const;
    TransactionType getType() const;

    std::string typeToString() const;
};