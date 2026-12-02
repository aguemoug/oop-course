/*
 * Lab 2 - Exercise 4, Q3 and Q4: Redesigning BankAccount
 *
 * setBalance() is removed. The balance can only change through operations
 * that make sense for a bank account, and each one checks the invariant
 * balance >= 0 before changing the state.
 *
 * Expected output (std::cout prints a bool as 1 or 0):
 *   1
 *   1
 *   70
 *   0
 *   0
 *   70
 */
#include <iostream>

class BankAccount {
private:
  double balance = 0; // invariant: balance >= 0

public:
  // A deposit must be positive. Returning a bool tells the caller whether
  // the operation was accepted, instead of failing silently.
  bool deposit(double amount) {
    if (amount <= 0)
      return false; // rejected: the balance is unchanged
    balance += amount;
    return true;
  }

  // A withdrawal must be positive and must not exceed the balance;
  // otherwise the balance would become negative.
  bool withdraw(double amount) {
    if (amount <= 0 || amount > balance)
      return false; // rejected: the balance is unchanged
    balance -= amount;
    return true;
  }

  // Read-only access: no method sets the balance to an arbitrary value.
  double getBalance() { return balance; }
};

int main() {
  BankAccount a;
  std::cout << a.deposit(100) << std::endl;  // 1  (balance = 100)
  std::cout << a.withdraw(30) << std::endl;  // 1  (balance = 70)
  std::cout << a.getBalance() << std::endl;  // 70
  std::cout << a.withdraw(500) << std::endl; // 0  rejected: 500 > 70
  std::cout << a.deposit(-5) << std::endl;   // 0  rejected: not positive
  std::cout << a.getBalance() << std::endl;  // 70 (unchanged)
  return 0;
}
