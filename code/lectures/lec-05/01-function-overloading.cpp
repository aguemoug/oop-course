/*
 * Lecture 5 - 01: Function overloading
 *
 * Two functions can have the SAME NAME if their PARAMETER LISTS differ
 * (number or types of parameters). At compile time, the compiler chooses
 * the version that matches the arguments of the call. The return type does
 * not count.
 *
 * Note the first call: max(4, 8.6). There is no max(int, double), so the
 * compiler converts 8.6 to the int 8 to call max(int, int), and prints 8.
 * g++ says nothing with -Wall -Wextra; -Wconversion would warn:
 *   conversion from 'double' to 'int' changes value from '8.6' to '8'
 *
 * Expected output:
 *   8
 *   9
 */
#include <iostream>

int max(int a, int b) { return a > b ? a : b; }
int max(int a, int b, int c) { return max(max(a, b), c); } // reuses the 1st

int main() {
  std::cout << max(4, 8.6) << std::endl;  // max(int, int): 8.6 becomes 8
  std::cout << max(1, 9, 7) << std::endl; // max(int, int, int)
}
