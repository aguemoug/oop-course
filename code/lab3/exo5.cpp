/*
 * Lab 3 - Exercise 5: What is a valid overload?
 *
 * Two functions can be overloaded only if their PARAMETER LISTS differ
 * (number or types of the parameters). The return type and the parameter
 * names do not count.
 * A call is AMBIGUOUS when two overloads match it equally well: the compiler
 * refuses to choose.
 *
 * Each row uses its own function name (fa, fb, ...) so that the rows can live
 * in the same file. Lines that do not compile are commented out.
 *
 * Expected output:
 *   fb(int, double)
 *   fd(int, int)
 *   fe(int)
 *   ff(long)
 *   ff(double)
 */
#include <iostream>

// (a) ERROR: the two functions differ only in their return type.
//   int fa(int);
//   double fa(int);
//   error: ambiguating new declaration of 'double fa(int)'

// (b) Valid overloads: the order of the parameter types differs.
void fb(int, double) { std::cout << "fb(int, double)\n"; }
void fb(double, int) { std::cout << "fb(double, int)\n"; }

// (c) ERROR: parameter names do not matter. This is the SAME function
// defined twice.
//   void fc(int a) {}
//   void fc(int b) {}
//   error: redefinition of 'void fc(int)'

// (d) The declarations are accepted, but fd(1) is ambiguous (see main).
void fd(int) { std::cout << "fd(int)\n"; }
void fd(int, int = 0) { std::cout << "fd(int, int)\n"; }

// (e) Valid overloads.
void fe(int) { std::cout << "fe(int)\n"; }
void fe(int *) { std::cout << "fe(int *)\n"; }

// (f) Valid overloads, but ff(3) is ambiguous (see main).
void ff(long) { std::cout << "ff(long)\n"; }
void ff(double) { std::cout << "ff(double)\n"; }

int main() {
  // (b) Exact match for fb(int, double).
  fb(1, 2.0);
  // fb(1, 2);
  //   error: call of overloaded 'fb(int, int)' is ambiguous
  // fb(int, double) needs to convert the 2nd argument (int -> double),
  // fb(double, int) needs to convert the 1st one (int -> double). Each one
  // is better on one argument and worse on the other: no winner.

  // (d) Both match fd(1) exactly: fd(int) directly, and fd(int, int = 0)
  // thanks to its default argument. Neither is better.
  // fd(1);
  //   error: call of overloaded 'fd(int)' is ambiguous
  fd(1, 2); // fine: only the second one accepts two arguments

  // (e) The integer 5 cannot be converted to a pointer, so only fe(int) is
  // viable.
  fe(5);

  // (f) int -> long and int -> double are both conversions of the same
  // rank, so neither is better.
  // ff(3);
  //   error: call of overloaded 'ff(int)' is ambiguous
  ff(3L);  // 3L is a long: exact match for ff(long)
  ff(3.0); // 3.0 is a double: exact match for ff(double)
  return 0;
}
