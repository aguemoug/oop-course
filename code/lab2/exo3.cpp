/*
 * Lab 2 - Exercise 3: Access control
 *
 * Q1. Which lines of main() produce a compilation error?
 * Lines (2), (4) and (5). They are commented out below so that the file
 * compiles; uncomment them one at a time to see each error.
 *
 * Rule: in a `class` members are PRIVATE by default, in a `struct` they are
 * PUBLIC by default. That is the only difference between the two keywords.
 *
 * Expected output:
 *   3
 */
#include <iostream>

class Account {
  double balance = 0; // no access label before it -> private (class)

public:
  void deposit(double amount) { balance += amount; }
};

struct Point { // struct -> x and y are public
  int x;
  int y;
};

class Size { // class with no `public:` -> w and h are private
  int w;
  int h;
};

int main() {
  Account a;
  a.deposit(100); // (1) OK: deposit() is a public method

  // (2) ERROR: balance is private (class, no `public:` before it).
  //   error: 'double Account::balance' is private within this context
  // a.balance = 500;

  Point p;
  p.x = 3; // (3) OK: the members of a struct are public by default

  // Size has no public member at all, so nothing can be done with its data.
  // (`s` is unused while (4) is commented out.)
  Size s;
  (void)s;
  // (4) ERROR: Size is a class, so w is private by default.
  //   error: 'int Size::w' is private within this context
  // s.w = 8;

  // (5) ERROR: READING a private member from outside the class is
  // forbidden too, not only writing it.
  //   error: 'double Account::balance' is private within this context
  // std::cout << a.balance;

  std::cout << p.x << std::endl; // prints 3
  return 0;
}
