#include <iostream>

class BankAccount {
private:
    double balance;
public:
    BankAccount(const double balance) : balance(balance) {}

    // Get balance value - const method as it doesn't modify the object
    double getBalance() const {
        return balance;
    }

    // Deposit money - returns true to confirm deposit
    bool deposit(const double amount) {
        if (amount > 0) {
            balance += amount;
            return true;
        }
        return false;
    }

    // Withdraw money - returns true to confirm withdrawal, false otherwise
    bool withdraw(const double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            return true;
        }
        return false;
    }
};

class Transaction {
private:
    BankAccount* from;
    BankAccount* to;
    double amount;
public:
    Transaction(BankAccount* const from, BankAccount* const to, const double amount) : from(from), to(to), amount(amount) {}

    bool execute() {
        // Try to withdraw from source account
        if (from->withdraw(amount)) {
            // If successful, deposit to destination account
            to->deposit(amount);
            return true;
        }
        return false;
    }
};

int main() {
    BankAccount* account1 = new BankAccount(1000.0);
    BankAccount* account2 = new BankAccount(500.0);

    Transaction* transaction = new Transaction(account1, account2, 500.0);
    bool res = transaction->execute();
    if (res) {
        std::cout << "Transaction successful" << std::endl;
    } else {
        std::cout << "Transaction failed" << std::endl;
    }

    std::cout << account1->getBalance() << std::endl;
    std::cout << account2->getBalance() << std::endl;
    delete account1;
    delete account2;

    account1 = new BankAccount(1000.0);
    account2 = new BankAccount(500.0);
    transaction = new Transaction(account1, account2, 5000.0);

    res = transaction->execute();
    if (res) {
        std::cout << "Transaction successful" << std::endl;
    } else {
        std::cout << "Transaction failed" << std::endl;
    }

    std::cout << account1->getBalance() << std::endl;
    std::cout << account2->getBalance() << std::endl;

    return 0;
}
