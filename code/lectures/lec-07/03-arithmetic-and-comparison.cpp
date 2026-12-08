/*
 * Lecture 7 - 03: Overloading + and ==
 *
 * Changed from 02: Point defines operator+ and operator==. An operator is a
 * function with a special name: p1 + p2 is a call to p1.operator+(p2).
 * The + and == lines now compile, but p1-- and p2++ are still errors: those
 * operators are not defined yet. This file does not compile, on purpose
 * (see 04).
 */
#include <iostream>

class Point {
  int x;
  int y;

public:
  Point(int x = 0, int y = 0) : x(x), y(y) {}
  void setpos(int x, int y) {
    this->x = x;
    this->y = y;
  }
  int getx() { return x; }
  int gety() { return y; }
  void display() { std::cout << "x:" << x << " y:" << y << "\n"; }

  // Binary operators, written as member functions: in p1 + p2, the left
  // operand is the object (this) and the right one is the parameter.
  // const: they do not modify the operands.
  Point operator+(const Point &other) const {
    return Point(x + other.x, y + other.y); // a NEW point
  }

  bool operator==(const Point &other) const {
    return x == other.x && y == other.y;
  }
};

int main() {
  Point p1(10, 20);
  Point p2(30, 70);

  p1--; // ERROR: still no operator--(int)
  p2++; // ERROR: still no operator++(int)

  auto p3 = p1 + p2; // OK: p1.operator+(p2)

  if (p1 == p2) { // OK: p1.operator==(p2)
    std::cout << "same point";
  }
}
