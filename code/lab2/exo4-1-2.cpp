/*
 * Lab 2 - Exercise 4, Q1 and Q2: Private is not enough
 *
 * The student's claim: "My attribute is private, so my class is
 * encapsulated." This program shows that the claim is wrong.
 *
 * Q1. The invariant a bank account must protect:
 *   balance >= 0 (the balance cannot become negative).
 *
 * Expected output:
 *   -1000
 */
#include <iostream>

class BankAccount {
private:
  double balance = 0;

public:
  // This setter accepts ANY value without checking it. It gives the outside
  // world the same power as a public attribute: making `balance` private
  // protects nothing.
  void setBalance(double b) { balance = b; }
  double getBalance() { return balance; }
};

int main() {
  BankAccount a;

  // Q2. No private member is touched, and the code compiles, yet the
  // invariant balance >= 0 is broken.
  a.setBalance(-1000);
  std::cout << a.getBalance() << std::endl; // -1000

  // Lesson: encapsulation is not simply "attributes private, methods
  // public". The public methods must also PROTECT the invariants
  // (see exo4-3-4.cpp).
  return 0;
}
