/*
 * Lab 3 - Exercise 7: Hunting ambiguous calls
 *
 * Q1. In the original class, overload B was
 *   void log(const char *msg, int level = 0)
 * and the calls were resolved as follows:
 *   (1) l.log("hi")     AMBIGUOUS: A and B (with its default level) both
 *                       match exactly.
 *         error: call of overloaded 'log(const char [3])' is ambiguous
 *   (2) l.log("hi", 2)  B: the only overload with two parameters.
 *   (3) l.log(404)      C: exact match.
 *   (4) l.log(3.5)      C: the only viable overload (a double cannot become
 *                       a pointer), so 3.5 is converted to 3. There is no
 *                       warning with -Wall -Wextra (only -Wconversion
 *                       reports it).
 *   (5) l.log('A')      C: the char is promoted to int (code 65).
 *
 * Q2. Smallest fix: REMOVE the default value of B (done below). log("hi")
 * now has only one exact match, A.
 * (Alternative fix: delete A and keep the default value in B.)
 *
 * Expected output:
 *   A:hi
 *   B:hi2
 *   C:404
 *   C:3
 *   C:65
 */
#include <iostream>

class Logger {
public:
  void log(const char *msg) { std::cout << "A:" << msg << "\n"; }
  // Fixed: no more `= 0`. B now requires two arguments, so it can no longer
  // compete with A for a call with one argument.
  void log(const char *msg, int level) {
    std::cout << "B:" << msg << level << "\n";
  }
  void log(int code) { std::cout << "C:" << code << "\n"; }
};

int main() {
  Logger l;
  l.log("hi");    // (1) A (was ambiguous)
  l.log("hi", 2); // (2) B
  l.log(404);     // (3) C
  l.log(3.5);     // (4) C: 3.5 converted to 3, prints C:3
  l.log('A');     // (5) C: 'A' promoted to 65, prints C:65
}
