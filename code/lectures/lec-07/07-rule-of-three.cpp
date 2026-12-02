/*
 * Lecture 7 - 07: The final Stack: the Rule of Three
 *
 * The complete class of the lecture ("The final Stack implementation").
 * Instead of forbidding copies, it implements them with DEEP copies:
 *   - copy constructor: allocates a NEW array and copies the elements;
 *   - copy assignment: allocates and fills the new array FIRST, then
 *     releases the old one (so the object stays valid if new fails), and
 *     handles self-assignment (s = s);
 *   - destructor: releases the array.
 * RULE OF THREE: a class that needs one of these three (because it owns a
 * resource) needs all three.
 * Read-only methods are const, and objects are passed by reference.
 *
 * Expected output:
 *   Stack [0 1 2 3 4 ]
 *   Stack [0 1 2 3 4 99 ]
 *   Stack [0 1 2 3 ]
 */
#include <iostream>
#include <stdexcept>

class Stack {
private:
  int *mem;
  int top;
  int capacity;

public:
  // Constructor
  Stack(int capacity = 100) : mem(nullptr), top(0), capacity(capacity) {
    if (capacity <= 0)
      throw std::invalid_argument("Stack capacity must be positive");

    mem = new int[capacity];
  }

  // Copy constructor: deep copy
  Stack(const Stack &other)
      : mem(new int[other.capacity]), top(other.top), capacity(other.capacity) {
    for (int i = 0; i < top; ++i)
      mem[i] = other.mem[i];
  }

  // Destructor
  ~Stack() { delete[] mem; }

  // Copy assignment operator: deep copy
  Stack &operator=(const Stack &other) {
    if (this == &other) // self-assignment: s = s;
      return *this;

    int *new_mem = new int[other.capacity];

    for (int i = 0; i < other.top; ++i)
      new_mem[i] = other.mem[i];

    delete[] mem; // release the old array only once the copy succeeded

    mem = new_mem;
    top = other.top;
    capacity = other.capacity;

    return *this; // allows a = b = c;
  }

  // Read-only member functions
  bool isEmpty() const { return top == 0; }
  bool isFull() const { return top == capacity; }
  int getSize() const { return top; }
  int getCapacity() const { return capacity; }

  void print() const {
    std::cout << "Stack [";
    for (int i = 0; i < top; ++i)
      std::cout << mem[i] << ' ';
    std::cout << "]\n";
  }

  // Member functions that modify the object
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

// Modifies the original stack: pass by reference
void fill(Stack &s) {
  for (int i = 0; i < 5; ++i)
    s.push(i);
}

// Only reads the stack: const reference
void show(const Stack &s) { s.print(); }

int main() {
  Stack s1(10);
  fill(s1);

  // Copy construction
  Stack s2 = s1;
  s2.push(99);

  // Copy assignment
  Stack s3;
  s3 = s1;
  s3.pop();

  show(s1); // Stack [0 1 2 3 4 ]
  show(s2); // Stack [0 1 2 3 4 99 ]
  show(s3); // Stack [0 1 2 3 ]
}
