/*
 * Lecture 7 - 05: Forbidding copy AND assignment
 *
 * There are two copy operations, and both copy the pointer by default:
 *   Stack s2 = s1;   creates s2      -> copy CONSTRUCTOR
 *   s2 = s1;         s2 exists       -> copy ASSIGNMENT operator
 * Deleting only the copy constructor (Lecture 6) leaves the assignment
 * open. Here both are deleted, so the assignment below is now rejected at
 * compile time. This file does not compile, on purpose.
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

  // Copy constructor: forbidden.
  // It takes a const reference: copying must not modify the original.
  Stack(const Stack &other) = delete;
  // Copy assignment operator: forbidden.
  Stack &operator=(const Stack &other) = delete;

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
  Stack s2;
  s2 = s1; // ERROR: the copy assignment operator is deleted
  s2.push(200);
  s1.push(400);
  std::cout << "S1 :";
  s1.print();

  std::cout << "S2 :";
  s2.print();
}
