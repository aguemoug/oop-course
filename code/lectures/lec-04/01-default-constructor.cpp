/*
 * Lecture 4 - 01: The default constructor
 *
 * A CONSTRUCTOR is a special method with the name of the class and no
 * return type. It is called AUTOMATICALLY when an object is created, so the
 * object can never be used uninitialized (the "forgot to call init()"
 * problem of procedural code disappears).
 * A constructor without parameters is called the DEFAULT constructor.
 *
 * This program prints nothing: it only shows WHEN the constructor runs.
 * Next file: the same constructor written with an initializer list.
 */
#include <iostream>
#define CAPACITY 100

class Stack {
private:
  // attributes = state
  int mem[CAPACITY];
  int top;

public:
  // Constructor: same name as the class, no return type (not even void).
  // It puts the object in a valid initial state: an empty stack.
  Stack() {
    top = 0;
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
  Stack s; // the constructor is called automatically here: s is empty
  // s.push(7);
  // std::cout << "Stack size : " << s.size() << std::endl; // 1
}
