/*
 * Lecture 6 - 05: Pointers and references to objects
 *
 * A pointer and a reference both give access to an existing object
 * without copying it:
 *   - pointer:   Stack *sp = &s;   then  (*sp).push(..)  or  sp->push(..)
 *   - reference: Stack &r = s;     then  r.push(..), as if it were s
 * A reference must be initialized and always refers to the same object.
 * All four pushes below go into the SAME stack s: there is only ONE
 * constructor call and ONE destructor call.
 *
 * fill() takes its Stack BY VALUE: calling fill(s) would copy s (shallow
 * copy, see 02) and crash. That is why objects are passed by reference
 * (06).
 *
 * Expected output:
 *   Constructor of Stack called with capacity : 100
 *   Stack [10 20 30 40 ]
 *   Destructor of Stack called
 */
#include <iostream>

class Stack {
private:
  // attributes = state
  int *mem;
  int top;
  int capacity;

public:
  Stack(int capacity = 100) : mem(nullptr), top(0), capacity(capacity) {
    mem = new int[capacity];
    std::cout << "Constructor of Stack called with capacity : " << capacity
              << "\n";
  }

  ~Stack() {
    delete[] mem;
    mem = nullptr;
    std::cout << "Destructor of Stack called \n";
  }

  // methods
  bool isEmpty() { return top == 0; }
  bool isFull() { return top == capacity; }

  // getters
  int getSize() { return top; }
  int getCapacity() { return capacity; }

  void push(int value) {
    if (isFull())
      return;
    mem[top++] = value;
  }

  int pop() {
    if (isEmpty())
      return 0;
    return mem[--top];
  }

  void print() {
    std::cout << "Stack [";
    for (int i = 0; i < top; i++)
      std::cout << mem[i] << " ";
    std::cout << "]" << std::endl;
  }
};

// DANGER: s is a copy of the argument. Not called in this program.
void fill(Stack s) {
  for (int i = 0; i < 10; i++) {
    s.push(i);
  }
}

int main() {
  int a = 10;  // a is an int variable
  int *p = &a; // p is a pointer to the int variable a
  int &r = a;  // r is a reference to a

  *p = 30; // using the pointer to access the variable a
  r = 40;  // using the reference r to access the variable a (a is now 40)

  Stack s;          // s is an object of the class Stack
  Stack *sp = &s;   // sp is a pointer to s
  Stack &s_ref = s; // s_ref is a reference to the object s

  s.push(10);     // using the instance s
  (*sp).push(20); // using the pointer to access s
  sp->push(30);   // using the pointer to access s (shorthand)
  s_ref.push(40); // using the reference to access s
  s.print();      // Stack [10 20 30 40 ]: one single stack
}
