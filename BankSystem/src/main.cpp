#include <iostream>
#include "Bank.h"
#include "Utils.h"

// -------------------- helpers --------------------

static Date readDateSimple(const std::string& title) {
    Date d;
    std::cout << title << "\n";
    Utils::readInt("  Day: ", d.day);
    Utils::readInt("  Month: ", d.month);
    Utils::readInt("  Year: ", d.year);
    return d;
}

static Address readAddress() {
    Address a;
    a.streetHouse = Utils::readLine("Street and house: ");
    a.city = Utils::readLine("City: ");
    a.postalCode = Utils::readLine("Postal code: ");
    a.country = Utils::readLine("Country: ");
    return a;
}

static void printMenu() {
    std::cout
        << "\n=== BANK SYSTEM MENU ===\n"
        << "1) Add regular client\n"
        << "2) Add premium client\n"
        << "3) List clients\n"
        << "4) Find client by id\n"
        << "5) Edit client\n"
        << "6) Remove client\n"
        << "---- Accounts ----\n"
        << "7) Open account\n"
        << "8) Close account\n"
        << "9) List accounts of client\n"
        << "10) Find account\n"
        << "11) List all accounts\n"
        << "---- Operations ----\n"
        << "12) Deposit\n"
        << "13) Withdraw\n"
        << "14) Transfer\n"
        << "---- Reports ----\n"
        << "15) Bank info\n"
        << "16) Transactions history\n"
        << "17) Statistics\n"
        << "0) Exit\n";
}

// -------------------- main --------------------

int main() {
    Bank bank;

    while (true) {
        printMenu();

        int choice = -1;
        if (!Utils::readInt("Choose: ", choice)) {
            std::cout << "Invalid input.\n";
            continue;
        }

        switch (choice) {
            case 0:
                std::cout << "Bye!\n";
                return 0;

            case 1: { // add regular client
                std::string fn = Utils::readLine("First name: ");
                std::string ln = Utils::readLine("Last name: ");
                Address addr = readAddress();
                Date reg = readDateSimple("Registration date:");
                int id = bank.addRegularClient(fn, ln, addr, reg);
                std::cout << "Added regular client with id: " << id << "\n";
                break;
            }

            case 2: { // add premium client
                std::string fn = Utils::readLine("First name: ");
                std::string ln = Utils::readLine("Last name: ");
                Address addr = readAddress();
                Date reg = readDateSimple("Registration date:");

                int level = 1;
                double discount = 0.0;
                Utils::readInt("Premium level (1..5): ", level);
                Utils::readDouble("Discount percent: ", discount);

                int id = bank.addPremiumClient(fn, ln, addr, reg, level, discount);
                std::cout << "Added premium client with id: " << id << "\n";
                break;
            }

            case 3:
                bank.listClients();
                break;

            case 4: { // find client
                int id;
                if (!Utils::readInt("Client id: ", id)) break;
                Client* c = bank.findClient(id);
                if (!c) std::cout << "Client not found.\n";
                else c->printInfo();
                break;
            }

            case 5: { // edit client
                int id;
                if (!Utils::readInt("Client id: ", id)) break;
                Client* c = bank.findClient(id);
                if (!c) {
                    std::cout << "Client not found.\n";
                    break;
                }

                std::cout << "1) Edit name\n2) Edit address\n";
                int sub;
                if (!Utils::readInt("Choose: ", sub)) break;

                if (sub == 1) {
                    std::string fn = Utils::readLine("New first name: ");
                    std::string ln = Utils::readLine("New last name: ");
                    std::cout << (bank.editClientName(id, fn, ln) ? "Updated.\n" : "Failed.\n");
                } else if (sub == 2) {
                    Address addr = readAddress();
                    std::cout << (bank.editClientAddress(id, addr) ? "Updated.\n" : "Failed.\n");
                }
                break;
            }

            case 6: { // remove client
                int id;
                if (!Utils::readInt("Client id: ", id)) break;
                std::cout << (bank.removeClient(id)
                    ? "Client removed.\n"
                    : "Cannot remove (has active accounts or not found).\n");
                break;
            }

            case 7: { // open account
                int clientId;
                if (!Utils::readInt("Client id: ", clientId)) break;

                std::cout << "1) Checking\n2) Savings\n";
                int t;
                if (!Utils::readInt("Type: ", t)) break;

                AccountType type = (t == 2) ? AccountType::Savings : AccountType::Checking;
                Date open = readDateSimple("Open date:");

                auto acc = bank.openAccount(clientId, type, open);
                if (!acc) std::cout << "Client not found.\n";
                else std::cout << "Opened account number: " << *acc << "\n";
                break;
            }

            case 8: { // close account
                int acc;
                if (!Utils::readInt("Account number: ", acc)) break;
                std::cout << (bank.closeAccount(acc)
                    ? "Account closed.\n"
                    : "Cannot close (balance not zero / not found).\n");
                break;
            }

            case 9: { // list accounts of client
                int clientId;
                if (!Utils::readInt("Client id: ", clientId)) break;
                bank.listAccountsOfClient(clientId);
                break;
            }

            case 10: { // find account
                int acc;
                if (!Utils::readInt("Account number: ", acc)) break;
                Account* a = bank.findAccount(acc);
                if (!a) {
                    std::cout << "Account not found.\n";
                } else {
                    std::cout << "Account #" << a->getNumber()
                              << " | clientId=" << a->getOwnerClientId()
                              << " | type=" << a->typeToString()
                              << " | balance=" << a->getBalance()
                              << " | " << (a->isActive() ? "ACTIVE" : "CLOSED")
                              << "\n";
                }
                break;
            }

            case 11:
                bank.listAllAccounts();
                break;

            case 12: { // deposit
                int acc;
                double amount;
                if (!Utils::readInt("Account number: ", acc)) break;
                if (!Utils::readDouble("Amount: ", amount)) break;
                std::cout << (bank.deposit(acc, amount) ? "OK.\n" : "Failed.\n");
                break;
            }

            case 13: { // withdraw
                int acc;
                double amount;
                if (!Utils::readInt("Account number: ", acc)) break;
                if (!Utils::readDouble("Amount: ", amount)) break;
                std::cout << (bank.withdraw(acc, amount) ? "OK.\n" : "Failed.\n");
                break;
            }

            case 14: { // transfer
                int fromAcc, toAcc;
                double amount;
                if (!Utils::readInt("From account: ", fromAcc)) break;
                if (!Utils::readInt("To account: ", toAcc)) break;
                if (!Utils::readDouble("Amount: ", amount)) break;
                std::cout << (bank.transfer(fromAcc, toAcc, amount) ? "OK.\n" : "Failed.\n");
                break;
            }

            case 15:
                bank.printBankInfo();
                break;

            case 16:
                bank.printTransactions();
                break;

            case 17:
                bank.printStatistics();
                break;

            default:
                std::cout << "Unknown command.\n";
                break;
        }
    }
}
