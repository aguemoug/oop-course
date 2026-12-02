/*
 * Lab 3 - Exercise 9: Dynamic objects
 *
 * Q1. Output of the original program (without `delete r;`):
 *   create p
 *   create q
 *   create r
 *   destroy p
 *   middle
 *   destroy q
 *
 * Q2. The object created by `new Tracer("r")` is never destroyed. A dynamic
 * object lives until it is destroyed explicitly with delete. The end of main
 * destroys only the LOCAL object q, and the local POINTER r. The object r
 * pointed to stays in memory, and nobody can reach it any more.
 *
 * Q3. If Tracer owned a dynamic array (like IntArray), BOTH would leak: the
 * object itself, and the array it owns, because that array is only released
 * by the destructor, which never runs.
 *
 * Q4. The fixed program is below. Expected output:
 *   create p
 *   create q
 *   create r
 *   destroy p
 *   middle
 *   destroy r
 *   destroy q
 */
#include <iostream>

class Tracer {
private:
  const char *name;

public:
  Tracer(const char *n) : name(n) { std::cout << "create " << name << "\n"; }
  ~Tracer() { std::cout << "destroy " << name << "\n"; }
};

int main() {
  Tracer *p = new Tracer("p"); // dynamic: lives until `delete p`
  Tracer q("q");               // local: lives until the end of main
  Tracer *r = new Tracer("r"); // dynamic: lives until `delete r`
  delete p;                    // destructor of p, then memory released
  p = nullptr;
  std::cout << "middle\n";
  delete r; // Q4. the fix: without it, "destroy r" is never printed
  r = nullptr;
  return 0;
} // q is destroyed here, automatically
