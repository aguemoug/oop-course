/*
 * Lecture 7 - 01: Recap: the shallow copy problem
 *
 * Without a copy constructor of its own, `Stack s2 = s1;` uses the one the
 * compiler generates: it copies the pointer mem, so s1 and s2 SHARE one
 * array (shallow copy).
 *   - s1.push(400) writes at index 1 of the shared array: s2 sees it;
 *   - at the end of main the array is deleted twice: CRASH (double free).
 * The rest of the lecture fixes this: operators (02-04), the copy
 * assignment operator, = delete (05, 06), and deep copies (07).
 *
 * Expected output (then the crash, see below):
 *   S1 :Stack [100 400 ]
 *   S2 :Stack [100 400 ]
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
  Stack s1; // capacity 100
  s1.push(100);
  Stack s2 = s1; // s2 is a (shallow) copy of s1: same array
  s2.push(200);  // s2.top becomes 2, s1.top is still 1
  s1.push(400);  // overwrites the 200 in the shared array
  std::cout << "S1 :";
  s1.print();
  std::cout << "S2 :";
  s2.print();
} // the shared array is deleted twice -> crash
