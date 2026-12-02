/*
 * Lab 2 - Exercise 2: Class design
 *
 * The counter of Exercise 1 rewritten as a C++ class.
 *   - State: a single integer `value`, initially 0.
 *   - Behavior: increment(), decrement(), reset(), getValue().
 *   - Invariant: value >= 0 (decrement() on 0 does nothing).
 *   - The attribute is not accessible from outside the class.
 *
 * Expected output:
 *   2
 *   0
 */
#include <iostream>

// Q1. The class Counter.
class Counter {
private:
  // Default member initializer: every Counter object starts at 0, so the
  // "forgot to call counter_init()" problem of Exercise 1 disappears.
  int value = 0;

public:
  // The methods work on the object they are called on: no Counter parameter
  // any more (c.increment() instead of counter_inc(&c)).
  void increment() { value++; }

  // The method protects the invariant value >= 0: it refuses to go below 0.
  void decrement() {
    if (value > 0)
      value--;
  }

  void reset() { value = 0; }

  // `value` is private: the only way to READ it from outside is this getter.
  int getValue() { return value; }
};

int main() {
  Counter c; // value = 0

  // Q2. The value is 0 here, so the test `value > 0` fails and nothing
  // changes: the invariant value >= 0 holds.
  c.decrement(); // 0 (no effect)

  c.increment();                          // 1
  c.increment();                          // 2
  c.increment();                          // 3
  c.decrement();                          // 2
  std::cout << c.getValue() << std::endl; // 2
  c.reset();                              // 0
  std::cout << c.getValue() << std::endl; // 0

  // Q3. Uncomment this line: it does not compile.
  //   error: 'int Counter::value' is private within this context
  // The data protection problem of Exercise 1 is solved: the value can only
  // be changed through the methods, which preserve the invariant.
  // c.value = -7;
  return 0;
}
