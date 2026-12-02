/*
 * Lab 3 - Exercise 11: A dynamic queue
 *
 * The Queue of Lab 2 (Exercise 6), with a capacity chosen at creation time.
 * The array is allocated with new[] in the constructors and released with
 * delete[] in the destructor.
 *
 * Invariants:
 *   capacity >= 1
 *   0 <= count <= capacity
 *   0 <= head < capacity
 *
 * Q2. Expected output:
 *   10
 *   Queue [10 20 30 ]
 *   Queue [20 30 99 ]
 *   Queue [10 20 30 40 ]
 */
#include <iostream>

// Q1. The class Queue.
class Queue {
private:
  // The initializer lists below follow THIS order (Exercise 3).
  int *mem;     // the array, allocated on the heap
  int head;     // index of the first element
  int count;    // number of elements
  int capacity; // size of the array

public:
  // Default argument: `Queue q;` gives a capacity of 10.
  // The parameter is called cap, not capacity: with the same name, inside
  // the body `capacity` would mean the PARAMETER (possibly <= 0), not the
  // checked member.
  // The invariant capacity >= 1 matters: with 0, isFull() would always be
  // true and `% capacity` would divide by zero; with a negative size, new[]
  // would fail (std::bad_array_new_length).
  Queue(int cap = 10)
      : mem(nullptr), head(0), count(0), capacity(cap > 0 ? cap : 1) {
    mem = new int[capacity];
  }

  // OVERLOADED constructor: a queue that already contains n values.
  // Q4 (bonus). Calling enqueue() from the body is safe: when the body runs,
  // all the members have been initialized by the list, and mem is
  // allocated just before the call. Calling it before `mem = new ...` would
  // write through a null pointer.
  Queue(int values[], int n)
      : mem(nullptr), head(0), count(0), capacity(n > 0 ? n : 1) {
    mem = new int[capacity];
    enqueue(values, n); // n <= 0: the loop does nothing, the queue is empty
  }

  // Q3 (bonus). `Queue q;` is NOT ambiguous: Queue(int values[], int n)
  // needs two arguments, so only Queue(int cap = 10) is viable.

  ~Queue() {
    delete[] mem; // new[] -> delete[]
    mem = nullptr;
  }

  bool isEmpty() { return count == 0; }
  bool isFull() { return count == capacity; }
  int getSize() { return count; }
  int getCapacity() { return capacity; }

  // Overloaded method, version 1: one value.
  void enqueue(int value) {
    if (isFull())
      return;                               // ignored: keeps count <= capacity
    mem[(head + count) % capacity] = value; // wraps around, as in Lab 2
    count++;
  }

  // Overloaded method, version 2: n values. It reuses version 1, so the
  // "full queue" check is written only once; values that do not fit are
  // ignored.
  void enqueue(int values[], int n) {
    for (int i = 0; i < n; i++)
      enqueue(values[i]); // one int argument -> calls version 1
  }

  int dequeue() {
    if (isEmpty())
      return 0; // the sheet says this case is not used; we stay safe anyway
    int value = mem[head];
    head = (head + 1) % capacity;
    count--;
    return value;
  }

  // Prints from the first to the last element: the i-th element is at
  // (head + i) % capacity, not at index i.
  void print() {
    std::cout << "Queue [";
    for (int i = 0; i < count; i++)
      std::cout << mem[(head + i) % capacity] << " ";
    std::cout << "]" << std::endl;
  }
};

int main() {
  Queue q1;                                   // Queue(int cap = 10)
  std::cout << q1.getCapacity() << std::endl; // 10

  Queue q2(3);
  int tab[4] = {10, 20, 30, 40};
  q2.enqueue(tab, 4); // only 3 elements fit: 40 is ignored
  q2.print();         // Queue [10 20 30 ]
  q2.dequeue();       // removes 10, head = 1
  q2.enqueue(99);     // stored at (1 + 2) % 3 = 0: the array wraps around
  q2.print();         // Queue [20 30 99 ]

  Queue q3(tab, 4); // Queue(int values[], int n): capacity 4
  q3.print();       // Queue [10 20 30 40 ]
} // q3, q2, q1 are destroyed: each destructor releases its own array
