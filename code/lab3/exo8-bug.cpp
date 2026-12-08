/*
 * Lab 3 - Exercise 8: Memory bug hunt (the buggy program)
 *
 * This program compiles (with warnings) but contains several memory bugs.
 * DO NOT rely on running it: its behavior is undefined, and it usually
 * crashes (for example "free(): double free detected"). The corrected
 * version is in exo8-fix.cpp.
 *
 * g++ -std=c++17 -Wall -Wextra detects bugs 2, 3 and 4:
 *   warning: 'void operator delete(void*, long unsigned int)' called on
 *            pointer returned from a mismatched allocation function
 *   warning: 'void free(void*)' called on pointer returned from a
 *            mismatched allocation function
 *   warning: 'void operator delete [](void*)' called on pointer returned
 *            from a mismatched allocation function
 * but NOT the leaks, the use after delete or the double delete. Compile with
 * -fsanitize=address to have them reported at run time.
 *
 * Rule: each way of allocating has exactly one matching way of releasing.
 *   new     -> delete
 *   new[]   -> delete[]
 *   malloc  -> free
 * Never mix them, release each block exactly once, and never use a block
 * after releasing it.
 */
#include <cstdlib>

int main() {
  int *a = new int[5];
  int *b = new int;
  int *c = (int *)malloc(3 * sizeof(int));
  int *d = new int(3);
  d = new int(4); // BUG 1 - memory leak: the address of int(3) is lost, so
                  //   that block can never be released.
  int *e = new int(9);
  delete a;   // BUG 2 - a comes from new[]: it needs delete[] a;
  free(b);    // BUG 3 - b comes from new: it needs delete b;
  delete[] c; // BUG 4 - c comes from malloc: it needs free(c);
  delete e;
  *e = 5;   // BUG 5 - use after delete: e is a DANGLING pointer, the block
            //   it points to no longer belongs to us.
  delete e; // BUG 6 - double delete: the same block is released twice.
  return 0; // BUG 7 - memory leak: int(4), pointed to by d, is never
            //   released.
}
