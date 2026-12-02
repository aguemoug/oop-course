/*
 * Lecture 8 - 03: Extending an existing class
 *
 * ClearableStack reuses ALL of Stack (push, pop, print, ...) and only adds
 * what is new: clear() and remaining(). It is written WITHOUT touching the
 * code of Stack.
 *   - its constructor passes the capacity to the Stack constructor;
 *   - mem, top and capacity are private in Stack, so the new methods use
 *     the public interface: isEmpty(), pop(), getCapacity(), getSize().
 *     remaining() is const, so the getters it calls must be const too.
 *
 * Expected output:
 *   Stack [10 20 30 ]
 *   2
 *   Stack []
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
  Stack(const Stack &other) = delete;            // copy forbidden
  Stack &operator=(const Stack &other) = delete; // assignment forbidden
  ~Stack() {
    delete[] mem;
    mem = nullptr;
  }

  // methods
  bool isEmpty() { return top == 0; }
  bool isFull() { return top == capacity; }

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

  // getters
  int getSize() const { return top; }
  int getCapacity() const { return capacity; }
};

class ClearableStack : public Stack {
public:
  ClearableStack(int capacity = 100) : Stack(capacity) {}

  void clear() {
    while (!isEmpty()) // inherited methods
      pop();
  }

  int remaining() const { return getCapacity() - getSize(); }
};

int main() {
  ClearableStack s(5);
  s.push(10); // inherited from Stack
  s.push(20);
  s.push(30);
  s.print();                          // Stack [10 20 30 ]
  std::cout << s.remaining() << '\n'; // 2
  s.clear();                          // new in ClearableStack
  s.print();                          // Stack []
}
