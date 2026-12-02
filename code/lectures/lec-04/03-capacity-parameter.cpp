/*
 * Lecture 4 - 03: A constructor with a parameter
 *
 * Changed from 02: the capacity is no longer a fixed #define. Each stack
 * chooses its own capacity when it is created:
 *     Stack s1(10), s2(20);
 * The constructor receives it as a parameter and allocates the array
 * dynamically with malloc. mem is now a POINTER, and capacity an attribute.
 *
 * The parameter is called cp, not capacity: inside the body, a parameter
 * named capacity would HIDE the attribute capacity (see 04).
 *
 * PROBLEM: nothing ever calls free(mem). Each Stack leaks its array when it
 * is destroyed. The destructor (05) fixes this.
 *
 * Expected output:
 *   Stack 1 capacity : 10
 *   Stack 2 capacity : 20
 */
#include <cstdlib> // malloc and free
#include <iostream>

class Stack {
private:
  // attributes = state
  int *mem; // now a pointer: the array is allocated by the constructor
  int top;
  int capacity; // capacity is now an attribute of each stack

public:
  Stack(int cp) {
    mem = nullptr;
    top = 0;
    capacity = cp;
    mem = (int *)malloc(capacity * sizeof(int));
    for (int i = 0; i < capacity; i++)
      mem[i] = 0;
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
  Stack s1(10), s2(20); // two objects with different capacities
  s1.push(10);
  s2.push(5);
  s1.push(8);
  std::cout << "Stack 1 capacity : " << s1.getCapacity() << std::endl;
  std::cout << "Stack 2 capacity : " << s2.getCapacity() << std::endl;
} // memory leak: the two arrays are never freed
