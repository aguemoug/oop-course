/*
 * Lecture 6 - 02: The shallow copy problem
 *
 * The generated copy constructor copies the members one by one. For Stack,
 * that copies the POINTER mem, not the array it points to (a SHALLOW copy):
 * s1 and s2 share ONE array.
 *   - s2.push(200) writes into the shared array, at index 0 of s2 (s2 has
 *     its own top), overwriting the 100 pushed by s1: s1 prints [200 ].
 *   - at the end of main, ~Stack runs for s2 and then for s1: the same
 *     array is deleted twice. The program CRASHES (double free).
 * Fixes (03, then Lecture 7): forbid the copy, or write a copy constructor
 * that performs a DEEP copy (a new array for the new object).
 *
 * Expected output (then the crash, see below):
 *   Stack [200 ]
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

  void print() {
    std::cout << "Stack [";
    for (int i = 0; i < top; i++)
      std::cout << mem[i] << " ";
    std::cout << "]" << std::endl;
  }
};

int main() {
  Stack s1;      // capacity 100
  Stack s2 = s1; // s2 is a copy of s1: same mem pointer!
  s1.push(100);
  s2.push(200); // overwrites the 100: the array is shared
  s1.print();   // Stack [200 ]
} // ~Stack() for s2, then for s1: delete[] twice on the same array -> crash
