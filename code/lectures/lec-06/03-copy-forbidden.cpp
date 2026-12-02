/*
 * Lecture 6 - 03: Forbidding the copy
 *
 * Changed from 02: the copy constructor is DELETED:
 *     Stack(const Stack &other) = delete;
 * The compiler no longer generates it, and any attempt to copy a Stack is
 * now a COMPILE-TIME error instead of a crash at run time:
 *     Stack s2 = s1;   // error: use of deleted function
 * This file does not compile, on purpose: the error is shown below.
 * Lecture 7 writes a real (deep) copy constructor instead.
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

  // Copy constructor: forbidden. Stack s2 = s1; no longer compiles.
  Stack(const Stack &other) = delete;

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

  void print() {
    std::cout << "Stack [";
    for (int i = 0; i < top; i++)
      std::cout << mem[i] << " ";
    std::cout << "]" << std::endl;
  }
};

int main() {
  Stack s1; // capacity 100
  s1.push(100);
  std::cout << "S1 :";
  s1.print();
  Stack s2 = s1; // ERROR: the copy constructor is deleted
  s2.push(200);
  std::cout << "S2 :";
  s2.print();
}
