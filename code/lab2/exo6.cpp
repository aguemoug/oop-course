/*
 * Lab 2 - Exercise 6: A queue
 *
 * A queue stores its elements in FIFO order (First In, First Out), here in a
 * circular array: when the end of the array is reached, the next element is
 * stored at the beginning again (index computed modulo CAPACITY).
 *
 * Q1. Invariants:
 *   0 <= count <= CAPACITY
 *   0 <= head < CAPACITY
 *
 * Q3. Expected output:
 *   5
 *   1 2
 *   5
 *   3 4 5 7 8
 */
#include <iostream>

#define CAPACITY 5

// Q2. The class Queue.
class Queue {
private:
  int mem[CAPACITY]{}; // {} initializes all the elements to 0
  int head = 0;        // index of the first (oldest) element
  int count = 0;       // number of elements in the queue

public:
  bool isEmpty() { return count == 0; }
  bool isFull() { return count == CAPACITY; }
  int size() { return count; }

  // Adds a value at the END of the queue.
  void enqueue(int value) {
    if (isFull())
      return; // keeps count <= CAPACITY
    // The free slot after the last element. The % makes the index wrap
    // around to the beginning of the array, so it stays in [0, CAPACITY).
    mem[(head + count) % CAPACITY] = value;
    count++;
  }

  // Removes and returns the value at the FRONT of the queue.
  int dequeue() {
    if (isEmpty())
      return 0; // keeps count >= 0 (0 is returned, as in Stack::pop())
    int value = mem[head];
    head = (head + 1) % CAPACITY; // the next element becomes the first
    count--;
    return value;
  }
};

int main() {
  Queue q;
  for (int i = 1; i <= 6; i++)
    q.enqueue(i); // the 6th call is ignored: the queue is full
  // mem = [1 2 3 4 5], head = 0, count = 5
  std::cout << q.size() << std::endl; // 5

  // Two separate statements so that 1 is guaranteed to print before 2
  // (in a single `cout << q.dequeue() << q.dequeue()` the order of the calls
  // is only guaranteed since C++17).
  std::cout << q.dequeue() << " ";
  std::cout << q.dequeue() << std::endl; // 1 2
  // mem = [1 2 3 4 5], head = 2, count = 3  (slots 0 and 1 are free)

  q.enqueue(7); // stored at (2 + 3) % 5 = 0: wraps around
  q.enqueue(8); // stored at (2 + 4) % 5 = 1
  // mem = [7 8 3 4 5], head = 2, count = 5
  std::cout << q.size() << std::endl; // 5

  while (!q.isEmpty())
    std::cout << q.dequeue() << " "; // 3 4 5 7 8 (FIFO order is kept)
  std::cout << std::endl;

  // Q4. Why head and count must stay private: if outside code could write
  // q.head = 7 or q.count = -3, dequeue() would read mem[7] (out of the
  // array) and size() would return a negative size. enqueue() and dequeue()
  // ASSUME that the invariants hold; only the class itself can guarantee
  // that, and only if the attributes are private.
  return 0;
}
