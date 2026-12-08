/*
 * Lab 3 - Exercise 2: Constructors and destructors, in order
 *
 * Rules:
 *   - A local object is CREATED when its declaration is executed.
 *   - It is DESTROYED at the closing } of the block where it was declared.
 *   - Objects of the same block are destroyed in the REVERSE order of their
 *     creation (last created, first destroyed).
 *
 * Q1. Expected output:
 *   create a
 *   create b
 *   create c
 *   destroy c
 *   destroy b
 *   create f-local
 *   in f
 *   destroy f-local
 *   create d
 *   end
 *   destroy d
 *   destroy a
 */
#include <iostream>

class Tracer {
private:
  const char *name;

public:
  // The constructor runs when the object is created...
  Tracer(const char *n) : name(n) { std::cout << "create " << name << "\n"; }
  // ...and the destructor runs automatically when it is destroyed.
  ~Tracer() { std::cout << "destroy " << name << "\n"; }
};

void f() {
  Tracer t("f-local"); // create f-local
  std::cout << "in f\n";
} // end of f: destroy f-local

int main() {
  Tracer a("a"); // create a
  {
    Tracer b("b"); // create b
    Tracer c("c"); // create c
  } // end of the inner block: destroy c, then destroy b (reverse order)
  f();
  Tracer d("d"); // create d
  std::cout << "end\n";
} // end of main: destroy d, then destroy a (reverse order)
