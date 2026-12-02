/*
 * Lab 3 - Exercise 1: Quick check (true or false)
 *
 * Each statement is shown with a small piece of code. The lines that do not
 * compile are commented out, with the error g++ prints; uncomment them one
 * at a time to see it.
 *
 * Compile: g++ -std=c++17 -Wall -Wextra exo1.cpp -o exo1
 *
 * Expected output:
 *   capacity 5
 *   create with new/delete
 *   destroy with new/delete
 *   x = 2, r = 2
 *   r = 2
 *   create first
 *   create second
 *   destroy second
 *   destroy first
 */
#include <cstdlib> // malloc, free
#include <iostream>

class Tracer {
private:
  const char *name;

public:
  Tracer(const char *n) : name(n) { std::cout << "create " << name << "\n"; }
  ~Tracer() { std::cout << "destroy " << name << "\n"; }
};

// Q1. FALSE: a constructor has NO return type, not even void.
//   void Tracer(const char *n) { ... }
//   error: return type specification for constructor invalid

// Q2. FALSE: a class has exactly ONE destructor. It takes no parameters, so
// it cannot be overloaded.
//   ~Tracer(int x) { ... }
//   error: destructors may not have parameters

// Q3. FALSE: as soon as we write a constructor, the compiler no longer
// generates the default constructor Stack().
class Stack {
private:
  int capacity;

public:
  Stack(int cap) : capacity(cap) {}
  int getCapacity() { return capacity; }
};

// Q4. FALSE: the return type does not distinguish overloads. A call f(1)
// would not tell the compiler which one to use.
//   int f(int);
//   double f(int);
//   error: ambiguating new declaration of 'double f(int)'

// Q5. FALSE: default values must be given from the RIGHT. b has no default,
// but a, on its left, has one.
//   void f(int a = 1, int b);
//   error: default argument missing for parameter 2 of 'void f(int, int)'

// Q7. FALSE: members are initialized in the order they are DECLARED in the
// class, whatever the order of the initializer list (see Exercise 3).
class Pair {
private:
  int first;  // declared first  -> initialized first
  int second; // declared second -> initialized second

public:
  // Written in declaration order, as it should be. Writing
  // `second(s), first(f)` would not change the order and gives -Wreorder.
  Pair(int f, int s) : first(f), second(s) {}
};

int main() {
  // Q3 continued.
  Stack s1(5); // OK: matches Stack(int)
  // Stack s2;
  //   error: no matching function for call to 'Stack::Stack()'
  std::cout << "capacity " << s1.getCapacity() << "\n";

  Pair p(1, 2);
  (void)p; // p is not used further

  // Q6. TRUE: delete calls the destructor, THEN frees the memory.
  Tracer *t1 = new Tracer("with new/delete");
  delete t1; // prints "destroy with new/delete"

  // free() only releases the bytes: no destructor is called. (malloc does
  // not call the constructor either, so we never mix malloc/free with
  // objects.)
  Tracer *t2 = (Tracer *)malloc(sizeof(Tracer));
  free(t2); // prints nothing

  // Q8. FALSE: a reference cannot be rebound. `r = y` does not make r refer
  // to y: it copies the VALUE of y into x (r is still an alias of x).
  int x = 1, y = 2;
  int &r = x;
  r = y;
  std::cout << "x = " << x << ", r = " << r << "\n"; // x = 2, r = 2
  y = 100;
  std::cout << "r = " << r << "\n"; // still 2: r does not follow y

  // Q9. TRUE: local objects of a block are destroyed in the REVERSE order
  // of their creation.
  {
    Tracer a("first");
    Tracer b("second");
  } // prints "destroy second" then "destroy first"
  return 0;
}
