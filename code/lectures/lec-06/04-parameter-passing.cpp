/*
 * Lecture 6 - 04: Passing arguments by value, by address, by reference
 *
 *   f1(int a)   BY VALUE: a is a COPY of x. Changing a does not change x.
 *   f2(int *a)  BY ADDRESS: a points to x; *a = ... changes x.
 *   f3(int &a)  BY REFERENCE: a is another name (an alias) for x;
 *               a = ... changes x, with no * and no &x at the call.
 * g++ -Wall even warns that f1 is useless:
 *   warning: parameter 'a' set but not used [-Wunused-but-set-parameter]
 *
 * Expected output:
 *   new value of x is :20
 *   new value of x is :100
 *   new value of x is :1000
 */
#include <iostream>
void f1(int a) { a = 10; }
void f2(int *a) { *a = 100; }
void f3(int &a) { a = 1000; }

int main() {
  int x = 20;
  f1(x); // pass by value: x is unchanged
  std::cout << "new value of x is :" << x << "\n";
  f2(&x); // pass by address
  std::cout << "new value of x is :" << x << "\n";
  f3(x); // pass by reference
  std::cout << "new value of x is :" << x << "\n";
}
