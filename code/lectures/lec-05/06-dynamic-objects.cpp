/*
 * Lecture 5 - 06: Dynamic objects
 *
 * Same Stack as 04. `new Stack` creates an object on the HEAP and calls its
 * constructor; it returns the address of the object. A dynamic object is
 * NOT destroyed at the end of the block: it lives until `delete`, which
 * calls the destructor (here, ~Stack releases the array) and then frees
 * the object itself. Forgetting the delete leaks both.
 * A pointer can be reused for a new object once the old one is deleted.
 *
 * Expected output:
 *   Stack [20 ]
 *   Stack [20 20 20 ]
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
  Stack *sp = nullptr; // sp is a pointer to a Stack object, currently null
  sp = new Stack;      // a dynamic Stack, default capacity 100
  sp->push(20);
  sp->print(); // Stack [20 ]
  delete sp;   // ~Stack() runs, then the object is freed

  sp = new Stack(200); // the same pointer, a new object (capacity 200)
  sp->push(20);
  sp->push(20);
  sp->push(20);
  sp->print(); // Stack [20 20 20 ]
  delete sp;
}
