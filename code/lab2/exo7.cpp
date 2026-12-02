/*
 * Lab 2 - Exercise 7: Design discussion
 *
 * Q1. Why is returning 0 from pop() a bad design?
 * 0 is also a value that can legitimately be stored in the stack, so the
 * caller cannot tell "the stack was empty" from "the top element was 0".
 * The error is silent.
 *
 * Q2. Two redesigns of pop() that report success or failure:
 *   (A) bool pop(int *value);  returns the status, gives the value through
 *                              a pointer
 *   (B) int pop(bool *ok);     returns the value, gives the status through
 *                              a pointer
 * Other acceptable answers: a documented precondition (the caller must check
 * isEmpty() first), bool pop(int &value) with a reference (Lecture 4), or
 * exceptions (later in the course).
 * push() should report failure the same way: bool push(int value).
 *
 * Both versions are implemented below. They can share the name pop because
 * their parameter types differ (overloading, see Lab 1).
 *
 * Expected output:
 *   0 is stored
 *   popped 0
 *   the stack is empty
 *   the stack is empty
 *   push 6 rejected: the stack is full
 */
#include <iostream>

#define CAPACITY 5

// The Stack of Lecture 3, with private attributes.
class Stack {
private:
  int mem[CAPACITY]{};
  int top = 0; // invariant: 0 <= top <= CAPACITY

public:
  bool isEmpty() { return top == 0; }
  bool isFull() { return top == CAPACITY; }
  int size() { return top; }

  // Reports failure instead of ignoring the value silently.
  bool push(int value) {
    if (isFull())
      return false; // stack unchanged
    mem[top++] = value;
    return true;
  }

  // (A) The status is the return value, the popped element goes to *value.
  bool pop(int *value) {
    if (isEmpty())
      return false; // stack and *value unchanged
    *value = mem[--top];
    return true;
  }

  // (B) The popped element is the return value, the status goes to *ok.
  int pop(bool *ok) {
    if (isEmpty()) {
      *ok = false;
      return 0; // meaningless: the caller must check *ok
    }
    *ok = true;
    return mem[--top];
  }
};

int main() {
  Stack s;
  s.push(0); // 0 is a perfectly valid element

  // Version (A): the caller can now distinguish a stored 0 from an error.
  int v;
  if (s.pop(&v))
    std::cout << v << " is stored" << std::endl;
  else
    std::cout << "the stack is empty" << std::endl;

  // Version (B).
  s.push(0);
  bool ok;
  int w = s.pop(&ok);
  if (ok)
    std::cout << "popped " << w << std::endl;
  else
    std::cout << "the stack is empty" << std::endl;

  // The stack is now empty: both versions report it.
  if (!s.pop(&v))
    std::cout << "the stack is empty" << std::endl;
  s.pop(&ok);
  if (!ok)
    std::cout << "the stack is empty" << std::endl;

  for (int i = 1; i <= 6; i++)
    if (!s.push(i))
      std::cout << "push " << i << " rejected: the stack is full" << std::endl;

  // Q3. Encapsulation is respected: mem and top stay private and only the
  // class modifies top. The invariant 0 <= top <= CAPACITY is still
  // protected, because pop() still checks isEmpty() before decrementing top
  // and push() checks isFull() before incrementing it. The new signatures
  // change how the result is REPORTED, not how the state is PROTECTED.
  return 0;
}
