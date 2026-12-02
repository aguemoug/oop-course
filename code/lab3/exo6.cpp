/*
 * Lab 3 - Exercise 6: Default arguments
 *
 * Rule: default values are given from the RIGHT. Once a parameter has a
 * default value, all the parameters after it must have one too.
 * When calling, arguments are matched from the LEFT, and an argument cannot
 * be skipped.
 *
 * Expected output:
 *   x=7 y=1 z=2
 *   x=7 y=8 z=2
 *   x=7 y=8 z=9
 *   ----------
 *   -----
 *   =====
 */
#include <iostream>

// Q1. a and c are legal; b and d are not.
void a(int x, int y = 1, int z = 2) {
  std::cout << "x=" << x << " y=" << y << " z=" << z << "\n";
}

// void b(int x = 1, int y, int z = 2);
//   error: default argument missing for parameter 2 of
//          'void b(int, int, int)'
// y has no default value, but x, on its left, has one.

void c(int x = 1, int y = 2) { std::cout << x << " " << y << "\n"; }

// void d(int x = 1, int y, int z);
//   error: default argument missing for parameter 2 of
//          'void d(int, int, int)'
// Same reason: y and z have no default value.

// Q3. Both parameters have a default value, so drawLine can be called with
// 0, 1 or 2 arguments.
void drawLine(int length = 10, char c = '-') {
  for (int i = 0; i < length; i++)
    std::cout << c;
  std::cout << "\n";
}

int main() {
  // Q2. The missing arguments take their default value, from the right.
  a(7);       // x=7 y=1 z=2
  a(7, 8);    // x=7 y=8 z=2
  a(7, 8, 9); // x=7 y=8 z=9
  // a(, 8);
  //   error: expected primary-expression before ',' token
  // An argument cannot be skipped: to give y, x must be given too.

  // Q3.
  drawLine();       // length = 10, c = '-'  -> ----------
  drawLine(5);      // length = 5,  c = '-'  -> -----
  drawLine(5, '='); // length = 5,  c = '='  -> =====
  // drawLine('=') would NOT give "==========": the first argument always
  // goes to length, so '=' would be converted to its code (61) and 61 dashes
  // would be printed.
  return 0;
}
