/*
 * Lab 3 - Exercise 8: Memory bug hunt (the corrected program)
 *
 * Every block is released exactly once, with the function that matches the
 * way it was allocated. See exo8-bug.cpp for the list of bugs.
 *
 * Tip: compile with -fsanitize=address to have the bugs of exo8-bug.cpp
 * reported at run time. This version runs without any report:
 *   g++ -std=c++17 -Wall -Wextra -g -fsanitize=address exo8-fix.cpp
 */
#include <cstdlib>

int main() {
  int *a = new int[5];
  int *b = new int;
  int *c = (int *)malloc(3 * sizeof(int));
  int *d = new int(3);
  delete d; // release the 1st block BEFORE losing its address (bug 1)
  d = new int(4);
  int *e = new int(9);

  delete[] a; // new[]  -> delete[]  (bug 2)
  delete b;   // new    -> delete    (bug 3)
  free(c);    // malloc -> free      (bug 4)
  delete e;
  e = nullptr; // e is no longer used after delete (bugs 5 and 6).
               // Deleting a null pointer does nothing, so a second
               // `delete e;` would now be harmless.
  delete d;    // release int(4) too (bug 7)
  return 0;
}
