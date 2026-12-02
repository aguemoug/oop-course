/*
 * Lab 3 - Exercise 4: A dynamic array
 *
 * IntArray OWNS a dynamically allocated array: it allocates it in the
 * constructor and releases it in the destructor. Invariant: size >= 1.
 *
 * Q2. Expected output:
 *   1 42
 *   1 7
 *   0 7
 *   0
 *   1
 */
#include <iostream>

// Q1. The class IntArray.
class IntArray {
private:
  int *data; // address of the first element of the array (on the heap)
  int size;  // number of elements; invariant: size >= 1

public:
  // The initializer list follows the declaration order (data, then size).
  // The constructor protects the invariant: n <= 0 gives a size of 1.
  IntArray(int n) : data(nullptr), size(n > 0 ? n : 1) {
    // Allocate with the MEMBER size (already checked), not with n.
    // The () after [size] sets every element to 0.
    data = new int[size]();
  }

  // Called automatically when the object is destroyed: the memory owned by
  // the object is released at the same time, so nothing leaks.
  // new[] -> delete[] (plain delete would be undefined behavior).
  ~IntArray() {
    delete[] data;
    data = nullptr;
  }

  int getSize() { return size; }

  // Every access checks the index first: data[index] is never read or
  // written outside the array.
  bool set(int index, int value) {
    if (index < 0 || index >= size)
      return false; // changes nothing
    data[index] = value;
    return true;
  }

  // `int &value` is a REFERENCE to the caller's variable: writing to value
  // writes to that variable. This gives the function a second result besides
  // the bool it returns. Without the &, the function would change a copy and
  // the caller's variable would never change.
  bool get(int index, int &value) {
    if (index < 0 || index >= size)
      return false; // value is left unchanged
    value = data[index];
    return true;
  }

  void fill(int value) {
    for (int i = 0; i < size; i++)
      data[i] = value;
  }
};

int main() {
  IntArray a(5); // [0 0 0 0 0]
  a.fill(7);     // [7 7 7 7 7]
  a.set(2, 42);  // [7 7 42 7 7]
  int v = -1;
  // Each `get` is in its own statement and runs before v is printed (C++17).
  std::cout << a.get(2, v) << " " << v << std::endl; // 1 42
  std::cout << a.get(0, v) << " " << v << std::endl; // 1 7
  std::cout << a.get(9, v) << " " << v << std::endl; // 0 7 (v unchanged)
  std::cout << a.set(5, 1) << std::endl;             // 0 (valid: 0..4)
  IntArray b(-3);                                    // invariant: size 1
  std::cout << b.getSize() << std::endl;             // 1
} // b then a are destroyed: their destructors release both arrays
