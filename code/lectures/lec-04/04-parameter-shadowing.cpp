/*
 * Lecture 4 - 04: The parameter shadowing trap
 *
 * Changed from 03: the parameter now has the same name as the attribute,
 * capacity. In the INITIALIZER LIST this is fine:
 *     capacity(capacity)  ->  member capacity = parameter capacity
 * the name before the parentheses is always a member.
 *
 * But inside the BODY, `capacity` means the PARAMETER: it hides (shadows)
 * the member. The constructor below wants to raise small capacities to 20,
 * but it changes its own parameter, not the member:
 *     if (capacity < 10) capacity = 20;   // the member stays 5!
 * The array is even allocated with the wrong size (20 ints for a stack of
 * capacity 5).
 *
 * Fixes: write this->capacity = 20; in the body, or better, check the value
 * in the initializer list: capacity(capacity < 10 ? 20 : capacity), then
 * use only the member in the body.
 *
 * Like 03, this version still leaks its arrays (no destructor yet).
 *
 * Expected output (the author expects 20 for stack 2):
 *   Stack 1 capacity : 10
 *   Stack 2 capacity : 5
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
  Stack(int capacity) : mem(nullptr), top(0), capacity(capacity) {
    if (capacity < 10) // BUG: `capacity` is the parameter here...
      capacity = 20;   // ...so the member keeps the value 5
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
  Stack s1(10), s2(5); // s2 should get the minimum capacity, 20
  s1.push(10);
  s2.push(5);
  s1.push(8);
  std::cout << "Stack 1 capacity : " << s1.getCapacity() << std::endl;
  std::cout << "Stack 2 capacity : " << s2.getCapacity() << std::endl; // 5
}
