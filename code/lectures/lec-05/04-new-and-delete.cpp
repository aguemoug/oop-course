/*
 * Lecture 5 - 04: new and delete
 *
 * Changed from 03: malloc/free are replaced by the C++ operators
 *     mem = new int[capacity];    ...    delete[] mem;
 * new knows the type (no cast, no sizeof) and, for objects, calls the
 * constructor; delete calls the destructor. An array allocated with new[]
 * must be released with delete[].
 * The overloaded constructor now takes its capacity from n, the number of
 * values.
 *
 * Expected output:
 *   Stack 1 capacity : 100
 *   Stack 2 capacity : 20
 *   Stack [5 1 15 22 ]
 *   Stack [1 15 22 ]
 */
#include <iostream>

class Stack {
private:
  // attributes = state
  int *mem;
  int top;
  int capacity;

public:
  // constructor with a default capacity of 100
  Stack(int capacity = 100) : mem(nullptr), top(0), capacity(capacity) {
    mem = new int[capacity]; // was: (int *)malloc(capacity * sizeof(int))
  }

  // overloaded constructor: a stack filled with the elements of an array
  Stack(int values[], int n) : mem(nullptr), top(0), capacity(n) {
    mem = new int[capacity];
    for (int i = 0; i < n; i++)
      push(values[i]);
  }

  ~Stack() {
    delete[] mem; // new[] -> delete[] (was: free(mem))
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

  // overloaded method: pushes all the elements of an array
  void push(int values[], int n) {
    for (int i = 0; i < n; i++)
      push(values[i]); // calls the first version of push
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
  Stack s1;     // no argument: the default capacity (100) is used
  Stack s2(20); // s1 and s2 are instances (objects) of the class Stack
  std::cout << "Stack 1 capacity : " << s1.getCapacity() << std::endl; // 100
  std::cout << "Stack 2 capacity : " << s2.getCapacity() << std::endl; // 20

  int tab[3] = {1, 15, 22}; // tab is an array
  s1.push(5);               // calls the first version of push
  s1.push(tab, 3);          // calls the second version of push
  s1.print();               // Stack [5 1 15 22 ]

  Stack s3(tab, 3); // calls the overloaded constructor: capacity 3
  s3.print();       // Stack [1 15 22 ]
}
