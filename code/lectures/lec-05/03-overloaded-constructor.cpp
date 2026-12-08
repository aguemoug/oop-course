/*
 * Lecture 5 - 03: Overloaded constructors and methods
 *
 * Constructors and methods can be overloaded like functions:
 *   - Stack(int capacity = 100)               an empty stack; the default
 *                                             argument also makes it the
 *                                             default constructor: Stack s;
 *   - Stack(int values[], int n, int cap = 100)  a stack filled from an array
 *   - push(int) and push(int values[], int n)    one value, or a whole array
 * The second push() reuses the first one, so the "stack full" check is
 * written only once.
 * The memory is still managed with malloc/free (04 switches to new/delete).
 *
 * Expected output:
 *   Stack 1 capacity : 100
 *   Stack 2 capacity : 20
 *   Stack [5 1 15 22 ]
 *   Stack [1 15 22 ]
 *   Stack 3 capacity : 100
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
  // constructor: now it has a default capacity of 100
  Stack(int capacity = 100) : mem(nullptr), top(0), capacity(capacity) {
    mem = (int *)malloc(capacity * sizeof(int));
  }

  // overloaded constructor: creates a stack filled with the array elements
  Stack(int values[], int n, int capacity = 100)
      : mem(nullptr), top(0), capacity(capacity) {
    mem = (int *)malloc(capacity * sizeof(int));
    for (int i = 0; i < n; i++)
      push(values[i]); // the loop could be replaced by push(values, n)
  }

  ~Stack() {
    free(mem);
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

  Stack s3(tab, 3); // calls the overloaded constructor
  s3.print();       // Stack [1 15 22 ]

  // the 3rd parameter of the overloaded constructor was omitted: default 100
  std::cout << "Stack 3 capacity : " << s3.getCapacity() << std::endl; // 100
}
