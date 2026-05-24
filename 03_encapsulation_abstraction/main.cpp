/**
 * Module 03: Encapsulation and Abstraction
 * 
 * Demonstrates:
 * 1. Encapsulation: Private members with public accessors (Getters/Setters) enforcing rules.
 * 2. Const member functions representing read-only actions.
 * 3. 'mutable' keyword allowing changes inside a const function.
 * 4. Friend function: Accessing private data of two instances.
 * 5. Friend class: A specialized class granted access to private members.
 */

#include <iostream>
#include <string>

// Forward declaration of BankAccount so BankAuditor can reference it
class BankAccount;

// --- 1. Friend Class Declaration ---
class BankAuditor {
public:
    // This class is a friend of BankAccount, so it can inspect all private variables directly.
    void inspectAccount(const BankAccount& account) const;
};

// --- 2. BankAccount Class Definition ---
class BankAccount {
private:
    std::string accountHolder;
    double balance;
    std::string pin;

    // A mutable variable can be modified even within a const member function!
    // Perfect for internal metrics, logging, or caching.
    mutable int balanceViewCount; 

public:
    // Parameterized Constructor
    BankAccount(std::string holder, double initialDeposit, std::string pinCode)
        : accountHolder(holder), pin(pinCode), balanceViewCount(0) {
        // Enforce rule at creation
        if (initialDeposit >= 0) {
            balance = initialDeposit;
        } else {
            balance = 0;
            std::cout << "[Warning] Initial deposit cannot be negative. Set to $0." << std::endl;
        }
    }

    // --- 3. Getters and Setters (Encapsulation APIs) ---
    
    // Getter: Expose state safely
    std::string getAccountHolder() const {
        return accountHolder;
    }

    // Const Member Function: Promised not to modify the logical state of BankAccount.
    // However, it can modify 'balanceViewCount' because it's marked 'mutable'!
    double getBalance() const {
        balanceViewCount++; // Allowed! balanceViewCount is mutable
        return balance;
    }

    int getViewCount() const {
        return balanceViewCount;
    }

    // Setter: Restrict state mutations based on validation rules
    void setPin(const std::string& oldPin, const std::string& newPin) {
        if (oldPin == pin) {
            if (newPin.length() == 4) {
                pin = newPin;
                std::cout << "[Success] PIN updated successfully for " << accountHolder << "." << std::endl;
            } else {
                std::cout << "[Error] New PIN must be exactly 4 digits long." << std::endl;
            }
        } else {
            std::cout << "[Error] Incorrect old PIN. Authorization failed." << std::endl;
        }
    }

    // Public API for transactional operations
    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            std::cout << "[Deposit] $" << amount << " deposited. New Balance: $" << balance << std::endl;
        } else {
            std::cout << "[Error] Deposit amount must be positive." << std::endl;
        }
    }

    void withdraw(double amount, const std::string& pinCode) {
        if (pinCode != pin) {
            std::cout << "[Error] Incorrect PIN! Access Denied." << std::endl;
            return;
        }

        if (amount <= 0) {
            std::cout << "[Error] Withdrawal amount must be positive." << std::endl;
            return;
        }

        if (amount > balance) {
            std::cout << "[Error] Insufficient funds! Available: $" << balance << std::endl;
            return;
        }

        balance -= amount;
        std::cout << "[Withdrawal] $" << amount << " withdrawn. New Balance: $" << balance << std::endl;
    }

    // --- 4. Friend Function Declaration ---
    // Declares an external global function as a 'friend'. It is NOT a member function of BankAccount,
    // but it can access BankAccount's private fields (like balance and accountHolder).
    friend void transferFunds(BankAccount& from, BankAccount& to, double amount);

    // --- 5. Friend Class Linkage ---
    // Declares the entire BankAuditor class as a friend.
    friend class BankAuditor;
};

// --- Friend Function Definition ---
// Notice: We don't use 'BankAccount::' because this is a standard global function!
void transferFunds(BankAccount& from, BankAccount& to, double amount) {
    std::cout << "\n[Wire Transfer] Attempting to transfer $" << amount 
              << " from " << from.accountHolder << " to " << to.accountHolder << "..." << std::endl;

    if (amount <= 0) {
        std::cout << "[Transfer Failed] Transfer amount must be positive." << std::endl;
        return;
    }

    // Accessing private 'balance' directly! Normally this would cause a compile error.
    if (from.balance >= amount) {
        from.balance -= amount;
        to.balance += amount;
        std::cout << "[Transfer Success] Wired $" << amount << " successfully!" << std::endl;
    } else {
        std::cout << "[Transfer Failed] Insufficient balance in " << from.accountHolder << "'s account." << std::endl;
    }
}

// --- Friend Class Method Definition ---
void BankAuditor::inspectAccount(const BankAccount& account) const {
    // BankAuditor can access private variables directly due to 'friend class BankAccount'
    std::cout << "\n[Bank Auditor Inspection]" << std::endl;
    std::cout << "Target Account Owner : " << account.accountHolder << std::endl;
    std::cout << "Internal Secure PIN  : " << account.pin << std::endl; // Accessing private PIN!
    std::cout << "Audited True Balance : $" << account.balance << std::endl;
    std::cout << "Account View Counter : " << account.balanceViewCount << " times viewed." << std::endl;
    std::cout << "----------------------------------------" << std::endl;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "   Module 03: Encapsulation & Abstraction" << std::endl;
    std::cout << "========================================" << std::endl << std::endl;

    // 1. Create Encapsulated Accounts
    std::cout << "--- 1. Creating Accounts and Enforcing Rules ---" << std::endl;
    BankAccount alice("Alice Smith", 500.0, "1234");
    BankAccount bob("Bob Jones", 1000.0, "9999");
    
    // Test encapsulation boundaries
    // alice.balance = 1000000.0; // ERROR! balance is private
    alice.deposit(150.0);
    alice.withdraw(100.0, "1234"); // Success
    alice.withdraw(100.0, "wrong_pin"); // Fails
    std::cout << std::endl;

    // 2. Demonstration of Const & Mutable
    std::cout << "--- 2. Const and Mutable Demonstration ---" << std::endl;
    // We create a read-only (const) pointer/reference to Bob's account
    const BankAccount& readOnlyBob = bob;
    
    // readOnlyBob.deposit(50); // ERROR! Cannot call non-const methods on a const object.
    std::cout << "Bob's Balance (via const reference): $" << readOnlyBob.getBalance() << std::endl;
    std::cout << "Bob's Balance (viewed again): $" << readOnlyBob.getBalance() << std::endl;
    
    // Show that 'balanceViewCount' was modified even though readOnlyBob is const!
    std::cout << "Bob's account was viewed " << readOnlyBob.getViewCount() << " times." << std::endl << std::endl;

    // 3. Friend Function Demonstration
    std::cout << "--- 3. Friend Function Demonstration ---" << std::endl;
    transferFunds(bob, alice, 300.0); // Directly modifies Bob and Alice's private balances
    std::cout << "Alice New Balance: $" << alice.getBalance() << std::endl;
    std::cout << "Bob New Balance: $" << bob.getBalance() << std::endl;

    // 4. Friend Class Demonstration
    std::cout << "--- 4. Friend Class Demonstration ---" << std::endl;
    BankAuditor IRS;
    IRS.inspectAccount(alice);
    IRS.inspectAccount(bob);

    return 0;
}
