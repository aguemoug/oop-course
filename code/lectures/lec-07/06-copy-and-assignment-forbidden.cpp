/*
 * Lecture 7 - 06: A Stack that cannot be copied
 *
 * Same class as 05: the copy constructor and the copy assignment operator
 * are both deleted. The program avoids copying, so it compiles and runs:
 * s1 and s2 are two independent stacks, each with its own array.
 * Uncommenting either copy gives a compile-time error instead of the
 * crash of 01.
 *
 * Expected output:
 *   S1 :Stack [100 400 ]
 *   S2 :Stack [200 ]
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
  // Stack s2 = s1; // ERROR: use of deleted function (copy constructor)
  Stack s2; // an independent, empty stack
  s2.push(200);
  s1.push(400);
  // s2 = s1;  // ERROR: use of deleted function (copy assignment)
  std::cout << "S1 :";
  s1.print();
  std::cout << "S2 :";
  s2.print();
}
