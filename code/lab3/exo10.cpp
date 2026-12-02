/*
 * Lab 3 - Exercise 10: References
 *
 * A reference is a second NAME for an existing variable (an alias). It must
 * be initialized when it is declared and can never be made to refer to
 * another variable.
 *
 * Expected output:
 *   10 3 10
 *   3 8
 */
#include <iostream>

void inc(int &x) { x++; }  // x is the caller's variable: it is modified
void incCopy(int x) { x++; } // x is a COPY: the caller's variable is not
                             // modified. g++ even warns that it is
                             // useless:
// warning: parameter 'x' set but not used [-Wunused-but-set-parameter]
void swap2(int &a, int &b) { // a and b are the caller's variables
  int t = a;
  a = b;
  b = t;
}

// Q3. return can send back only ONE value. mn and mx are aliases of the
// caller's variables, so the function writes its two results directly into
// them ("output parameters").
void minMax(int a, int b, int &mn, int &mx) {
  if (a < b) {
    mn = a;
    mx = b;
  } else {
    mn = b;
    mx = a;
  }
}

int main() {
  // Q1. Predict the output.
  int a = 1, b = 2;
  int &r = a;  // r is another name for a
  r = b;       // NOT a rebinding: copies b into a          -> a = 2
  r++;         // increments a                              -> a = 3
  inc(b);      // by reference                              -> b = 3
  incCopy(a);  // by value: increments a copy, a unchanged  -> a = 3
  b = 10;      //                                           -> b = 10
  swap2(a, b); // by reference                              -> a = 10, b = 3
  std::cout << a << " " << b << " " << r << std::endl; // 10 3 10
  // r is still an alias of a, so it prints the value of a.

  // Q2. Which lines are errors?
  int x = 3;
  int &y = x; // (1) OK: y is a second name for x
  (void)y;
  // int &z;     // (2) ERROR: a reference must be initialized
  //   error: 'z' declared as reference but not initialized
  // int &w = 5; // (3) ERROR: 5 is not a variable; a non-const reference
  //             //     must refer to an existing variable
  //   error: cannot bind non-const lvalue reference of type 'int&' to an
  //          rvalue of type 'int'

  // Q3.
  int lo, hi;
  minMax(8, 3, lo, hi); // mn is lo, mx is hi
  std::cout << lo << " " << hi << std::endl; // 3 8
}
