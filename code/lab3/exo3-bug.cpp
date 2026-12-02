/*
 * Lab 3 - Exercise 3, Q1 and Q2: The initializer list trap
 *
 * The original program. It compiles, but WITH WARNINGS, and prints a garbage
 * value for low instead of the expected "40 50". The fixes are in
 * exo3-fix.cpp.
 *
 * Q1. g++ -std=c++17 -Wall -Wextra exo3-bug.cpp prints:
 *   warning: 'Range::high' will be initialized after [-Wreorder]
 *   warning:   'int Range::low' [-Wreorder]
 *   warning:   when initialized here [-Wreorder]
 * Recent versions of GCC also print:
 *   warning: member 'Range::high' is used uninitialized [-Wuninitialized]
 *
 * Q2. Members are initialized in the order they are DECLARED in the class,
 * not in the order of the initializer list. low is declared first, so
 * low(high - 10) runs first, while high is still uninitialized: low gets an
 * undefined value (it can be anything). Only then does high(n) run.
 */
#include <iostream>

class Range {
private:
  int low;  // declared 1st -> initialized 1st
  int high; // declared 2nd -> initialized 2nd

public:
  // The order written here is IGNORED. What really happens:
  //   1. low  = high - 10;   // high is not initialized yet: garbage
  //   2. high = n;
  Range(int n) : high(n), low(high - 10) {}
  void print() { std::cout << low << " " << high << "\n"; }
};

int main() {
  Range r(50);
  r.print(); // the author expects: 40 50 (low is actually garbage)
}
