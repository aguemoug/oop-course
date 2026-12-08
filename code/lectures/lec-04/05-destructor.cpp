/*
 * Lecture 4 - 05: The destructor
 *
 * Changed from 04: the class gets a DESTRUCTOR, ~Stack(). It is called
 * AUTOMATICALLY when the object is destroyed, so the memory allocated by the
 * constructor is always released: no more leak.
 *   - same name as the class, preceded by ~;
 *   - no return type and no parameters, so it cannot be overloaded: a class
 *     has exactly one destructor.
 * The constructor and the destructor print a message, to show WHEN they
 * run. Local objects are destroyed at the end of their block, in the
 * REVERSE order of their creation: s2 first, then s1.
 *
 * Expected output:
 *   Stack of capacity 10 created by the constructor
 *   Stack of capacity 20 created by the constructor
 *   Stack 1 capacity : 10
 *   Stack 2 capacity : 20
 *   Stack of capacity 20 destroyed by the destructor
 *   Stack of capacity 10 destroyed by the destructor
 */
#include <cstdlib> // malloc and free
#include <iostream>

class Stack {
private:
  // attributes = state
  int *mem;
  int top;
  int capacity;

public:
  // constructor: acquires the resource (the array)
  Stack(int capacity) : mem(nullptr), top(0), capacity(capacity) {
    mem = (int *)malloc(capacity * sizeof(int));
    for (int i = 0; i < capacity; i++)
      mem[i] = 0;
    std::cout << "Stack of capacity " << capacity
              << " created by the constructor\n";
  }

  // destructor: releases the resource
  ~Stack() {
    free(mem);     // free the allocated memory
    mem = nullptr; // the pointer no longer points to valid memory
    std::cout << "Stack of capacity " << capacity
              << " destroyed by the destructor\n";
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
};

int main() {
  Stack s1(10), s2(20);
  std::cout << "Stack 1 capacity : " << s1.getCapacity() << std::endl;
  std::cout << "Stack 2 capacity : " << s2.getCapacity() << std::endl;
} // s2 then s1 are destroyed here, in reverse order of creation
