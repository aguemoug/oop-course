/*
 * Lecture 6 - 06: Passing objects by (const) reference
 *
 * Objects are passed by REFERENCE: no copy (fast, and no shallow copy
 * problem).
 *   - fill(Stack &s)        modifies the caller's stack;
 *   - show(const Stack &s)  promises NOT to modify it: through s, only
 *                           CONST methods can be called.
 * print() is declared const (void print() const), so show() may call it.
 * But show() also calls push(), which modifies the stack: the compiler
 * rejects it. This file does not compile, on purpose.
 * Fix: remove s.push(3) from show(), or take a non-const Stack & if show
 * really has to modify the stack.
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
  }

  ~Stack() {
    delete[] mem;
    mem = nullptr;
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

  void print() const {
    std::cout << "Stack [";
    for (int i = 0; i < top; i++)
      std::cout << mem[i] << " ";
    std::cout << "]" << std::endl;
  }
};

void fill(Stack &s) { // by reference: fills the caller's stack
  for (int i = 0; i < 10; i++) {
    s.push(i);
  }
}

void show(const Stack &s) { // by const reference: read-only access
  s.push(3);  // ERROR: push() is not const
  s.print();  // OK: print() is const
}

int main() {
  Stack s;
  s.push(100);
  fill(s);
  show(s);
}
