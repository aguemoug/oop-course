/*
 * Lab 3 - Exercise 3, Q3: Two fixes for the initializer list trap
 *
 * Expected output:
 *   40 50
 *   40 50
 */
#include <iostream>

// Fix 1: do not depend on another member, and write the list in
// declaration order. low is computed from the PARAMETER n, which always has
// a value.
class Range1 {
private:
  int low;
  int high;

public:
  Range1(int n) : low(n - 10), high(n) {}
  void print() { std::cout << low << " " << high << "\n"; }
};

// Fix 2: change the DECLARATION order, so that high really is initialized
// before low. The initializer list can then use high.
// This works, but it is fragile: someone reordering the attributes later
// would bring the bug back. Fix 1 is safer.
class Range2 {
private:
  int high; // now declared first -> initialized first
  int low;

public:
  Range2(int n) : high(n), low(high - 10) {}
  void print() { std::cout << low << " " << high << "\n"; }
};

int main() {
  Range1 r1(50);
  r1.print(); // 40 50
  Range2 r2(50);
  r2.print(); // 40 50
}
