#include <iostream>
#include <string>
using namespace std;

/***************************************************************
    SECTION 1 — BASE CLASS (Done by: Kyle Whitby - 2401010579)

    ✔ Account class
       - Manages balance
       - Supports deposits and withdrawals

   BASE CLASS: Account
   - Stores the balance
   - Allows deposits and withdrawals
   - Acts as the parent class for Savings and Chequing accounts
================================================================*/

class Account {
protected:   // Protected so derived classes can access balance
    double balance;

public:
    // Constructor: initializes account with a minimum of $1000
    Account(double init_balance) {
        if (init_balance >= 1000.00) {
            balance = init_balance;
        } else {
            balance = 0;
            cout << "Initial balance invalid. Setting balance to $0.00" << endl;
        }
    }

    // Deposit function
    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Successfully deposited: $" << amount << endl;
        } else {
            cout << "Deposit amount must be positive." << endl;
        }
    }

    // Virtual withdraw function so derived classes can override it
    virtual bool withdraw(double amount) {
        if (amount > balance) {
            cout << "Insufficient funds for withdrawal: $" << amount << endl;
            return false;
        } else if (amount <= 0) {
            cout << "Withdrawal amount must be positive." << endl;
            return false;
        } else {
            balance -= amount;
            cout << "Successfully withdrew: $" << amount << endl;
            return true;
        }
    }

    // Getter for balance
    double getBalance() const {
        return balance;
    }
};


/***************************************************************
    SECTION 2 — DERIVED CLASSES (Done by: Oneil Mullings - 2301011592)
        ✔ SavingsAccount class
       - Adds interest calculation

    ✔ ChequingAccount class
       - Adds transaction fee logic
       - Overrides withdraw function

***************************************************************/
class SavingsAccount : public Account {
private:
    double interestRate;

public:
    // Constructor passes balance → Account constructor
    SavingsAccount(double init_balance, double rate)
        : Account(init_balance), interestRate(rate) {}

    // Calculates interest earned
    double calculateInterest() const {
        return balance * interestRate;
    }
};

/*===============================================================
   DERIVED CLASS: ChequingAccount
   - Includes transaction fees on withdrawals
================================================================*/
class ChequingAccount : public Account {
private:
    double transactionFee;

public:
    // Constructor passes balance → Account constructor
    ChequingAccount(double init_balance, double fee)
        : Account(init_balance), transactionFee(fee) {}

    // Overriding withdraw to include fee
    bool withdraw(double amount) override {
        double totalAmount = amount + transactionFee;

        // Attempt to withdraw amount + fee
        if (Account::withdraw(totalAmount)) {
            cout << "Transaction fee of $" << transactionFee << " applied." << endl;
            return true;
        } else {
            cout << "Withdrawal failed. Fee of $" << transactionFee
                 << " NOT applied due to insufficient funds." << endl;
            return false;
        }
    }

    // Shows balance after subtracting fee (informational)
    double balanceAfterFee() const {
        return getBalance() - transactionFee;
    }
};
/***************************************************************
    SECTION 3 — MAIN PROGRAM (Done by: Shamari Blackwood - 2401010523)

    ✔ Creating objects for Savings and Chequing accounts
    ✔ Demonstrating deposit, withdraw, and interest
    ✔ Testing withdrawal success and failure
    ✔ Displaying final balances


   MAIN PROGRAM
   - Demonstrates use of SavingsAccount and ChequingAccount
   - Shows inheritance and overriding in action
***************************************************************/

int main() {

    /*-----------------------------------------------------------
      SAVINGS ACCOUNT TEST
    -----------------------------------------------------------*/
    SavingsAccount saveAcc(5000.00, 0.05);  // 5% interest rate

    cout << "\n--- Savings Account Test ---\n";

    // Calculate interest
    double interest = saveAcc.calculateInterest();
    cout << "Interest earned: $" << interest << endl;

    // Deposit earned interest into the account
    saveAcc.deposit(interest);
    cout << "New Balance after interest deposit: $"
         << saveAcc.getBalance() << endl;



    /*-----------------------------------------------------------
      CHEQUING ACCOUNT TEST
    -----------------------------------------------------------*/
    ChequingAccount chkAcc(3000.00, 100.00);  // $100 fee per transaction

    cout << "\n--- Chequing Account Test ---\n";
    cout << "Attempting withdrawal of $1000...\n";

    // Test a normal withdrawal with fee
    chkAcc.withdraw(1000);
    cout << "Balance after withdrawal + fee: $"
         << chkAcc.getBalance() << endl;


    cout << "\nAttempting withdrawal exceeding balance...\n";

    // Test a failed withdrawal (fee not charged)
    chkAcc.withdraw(5000);
    cout << "Balance remains: $" << chkAcc.getBalance() << endl;

    return 0;
}