/*
 * Lecture 9 - 01: Inheritance and access specifiers
 *
 * What a derived class, and outside code, can access depends on:
 *   - the access level of the member in the base class:
 *       private    only the members of A itself (never the derived classes)
 *       protected  A and the classes derived from it
 *       public     everyone
 *   - the inheritance mode (public / protected / private), which sets the
 *     MAXIMUM access level of the inherited members in the derived class:
 *       public inheritance     public stays public, protected stays protected
 *       protected inheritance  public becomes protected
 *       private inheritance    public and protected become private
 * Inside B, C and D the results are the same; the modes differ for outside
 * code (main) and for classes derived further (E, F).
 * The lines marked ERROR are commented out: uncomment one to see the error.
 * The program prints nothing.
 */
#include <iostream>

class A {
private:
  int a1;
  void private_a_method() {} // private: only members of A

protected:
  int a2;
  void protected_a_method() {} // protected: A and its derived classes

public:
  int a3;
  void public_a_method() {} // public: accessible everywhere
};

// ---------- public inheritance ----------
class B : public A {
public:
  void b_method() {
    // a1 = 4;                 // ERROR: a1 is private in A
    a2 = 5;               // OK: stays protected in B
    a3 = 6;               // OK: stays public in B
    public_a_method();    // OK
    protected_a_method(); // OK
    // private_a_method();     // ERROR: private in A
  }
};

// ---------- protected inheritance ----------
class C : protected A {
public:
  void c_method() {
    // a1 = 4;                 // ERROR: a1 is private in A
    a2 = 5;               // OK: protected in C
    a3 = 6;               // OK: public in A becomes protected in C
    public_a_method();    // OK
    protected_a_method(); // OK
    // private_a_method();     // ERROR: private in A
  }
};

// ---------- private inheritance ----------
class D : private A {
public:
  void d_method() {
    // a1 = 4;                 // ERROR: a1 is private in A
    a2 = 5;               // OK: becomes private in D
    a3 = 6;               // OK: becomes private in D
    public_a_method();    // OK
    protected_a_method(); // OK
    // private_a_method();     // ERROR: private in A
  }
};

// ---------- effect on further derivation ----------
class E : public C { // E derives from C (protected A)
public:
  void e_method() {
    a3 = 1; // OK: a3 is protected in C, so E can reach it
  }
};

class F : public D { // F derives from D (private A)
public:
  void f_method() {
    // a3 = 1;  // ERROR: A's members are private in D, so inaccessible in F
  }
};

int main() {
  A a;
  a.a3 = 4;            // OK: public
  a.public_a_method(); // OK
  // a.a2 = 4;  // ERROR: protected, not accessible outside the class

  B b;
  b.a3 = 4;            // OK: public inheritance keeps a3 public
  b.public_a_method(); // OK
  // b.a2 = 4;                 // ERROR: protected in B

  C c;
  // c.a3 = 4;                 // ERROR: a3 is protected in C
  // c.public_a_method();      // ERROR: protected in C

  D d;
  // d.a3 = 4;                 // ERROR: a3 is private in D
  // d.public_a_method();      // ERROR: private in D

  // The public methods of B, C and D are always callable: inside them, the
  // inherited members are accessible whatever the inheritance mode.
  b.b_method();
  c.c_method();
  d.d_method();
  return 0;
}
