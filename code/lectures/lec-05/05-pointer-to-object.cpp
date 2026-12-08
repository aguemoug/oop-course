/*
 * Lecture 5 - 05: A pointer to an object
 *
 * Same Stack as 04. A pointer can hold the address of an object; the
 * members are then reached with `->` instead of `.`:
 *     sp->push(44);    is the same as    (*sp).push(44);
 * Here sp points to a LOCAL object, s: s is still destroyed automatically
 * at the end of main, so there is nothing to delete.
 *
 * Expected output:
 *   Stack [10 44 ]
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
  Stack s(20);         // s is an instance of the class Stack
  Stack *sp = nullptr; // sp is a pointer to a Stack object, currently null
  sp = &s;             // the address of s is assigned to the pointer sp
  s.push(10);          // push 10 to the stack s using the instance name
  sp->push(44);        // push 44 to the same stack s, through the pointer
  s.print();           // Stack [10 44 ]
}
