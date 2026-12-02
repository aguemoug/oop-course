/*
 * Lecture 4 - 02: The initializer list
 *
 * Changed from 01: top is now set in the INITIALIZER LIST, the part
 * between `:` and `{` of the constructor:
 *     Stack() : top(0) { ... }
 * The members listed there are initialized BEFORE the body runs, in the
 * order they are declared in the class. Assigning them in the body
 * (top = 0;) also works for an int, but the initializer list is the C++ way:
 * it initializes the member directly instead of assigning it afterwards.
 *
 * Expected output:
 *   Stack size : 1
 */
#include <iostream>
#define CAPACITY 100

class Stack {
private:
  // attributes = state
  int mem[CAPACITY];
  int top;

public:
  // constructor: top is initialized by the initializer list
  Stack() : top(0) {
    for (int i = 0; i < CAPACITY; i++)
      mem[i] = 0;
  }

  // methods
  bool isEmpty() { return top == 0; }
  bool isFull() { return top == CAPACITY; }
  int size() { return top; }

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
};

int main() {
  Stack s; // the constructor is called automatically here
  s.push(7);
  std::cout << "Stack size : " << s.size() << std::endl; // 1
}
