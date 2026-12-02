/*
 * Lecture 5 - 02: Default arguments
 *
 * A parameter can have a DEFAULT VALUE, used when the caller omits that
 * argument. Default values must be given from the RIGHT: once a parameter
 * has one, all the parameters after it must have one too, because the
 * arguments of a call are matched from the left.
 *
 * Expected output:
 *   1024
 *   25
 */
#include <iostream>

// if exp is not provided, 2 is used instead
int power(int base, int exp = 2) {
  int result = 1;
  for (int i = 0; i < exp; i++)
    result *= base;
  return result;
}

int main() {
  std::cout << power(2, 10) << std::endl; // 1024: base = 2, exp = 10
  std::cout << power(5) << std::endl;     // 25: base = 5, exp = 2 (default)
}
