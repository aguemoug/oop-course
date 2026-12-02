/*
 * Lab 2 - Exercise 5: Finding invariants
 *
 * An INVARIANT is a condition that every valid object of a class must
 * satisfy at all times (between two method calls). The attributes are made
 * private so that only the methods, which check the invariant, can change
 * them.
 *
 * This exercise asks only for the invariants: the classes below contain just
 * the attributes, with the invariant written next to them. Queue is
 * implemented completely in exo6.cpp.
 */

class Rectangle {
  double width;  // invariant: width > 0
  double height; // invariant: height > 0
  // A rectangle with a zero or negative side does not exist.
};

class Time {
  int hours;   // invariant: 0 <= hours < 24
  int minutes; // invariant: 0 <= minutes < 60
  // 24:00 or 10:75 are not valid times: 60 minutes is the next hour.
};

class Temperature {
  double kelvin; // invariant: kelvin >= 0
  // 0 K is absolute zero: nothing can be colder.
};

class Grade {
  int value; // invariant: 0 <= value <= 20 (a mark out of 20)
};

#define CAPACITY 5
class Queue {
  int mem[CAPACITY];
  int head;  // invariant: 0 <= head < CAPACITY (a valid index of mem)
  int count; // invariant: 0 <= count <= CAPACITY
};

int main() { return 0; }
