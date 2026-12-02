/*
 * Lecture 7 - 04: Overloading ++ and --
 *
 * Changed from 03: Point defines the prefix (++p, --p) and postfix (p++,
 * p--) versions of the increment and decrement operators. Everything
 * compiles now.
 *   - prefix modifies the object and returns a reference to it;
 *   - postfix saves the old value, increments, and returns the OLD value.
 *
 * Expected output:
 *   x:40 y:90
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

  // prefix: ++p. Modifies the object and returns IT (a reference).
  Point &operator++() {
    ++x;
    ++y;
    return *this; // return the modified object
  }

  // postfix: p++. The unused int parameter only distinguishes it from the
  // prefix version. Returns a COPY of the OLD value.
  Point operator++(int) {
    Point old = *this; // save the old value
    ++(*this);         // reuse the prefix version
    return old;        // return the old value
  }

  // prefix: --p
  Point &operator--() {
    --x;
    --y;
    return *this;
  }

  // postfix: p--
  Point operator--(int) {
    Point old = *this;
    --(*this);
    return old;
  }
};

int main() {
  Point p1(10, 20);
  Point p2(30, 70);

  p1--; // p1 becomes (9, 19)
  p2++; // p2 becomes (31, 71)

  auto p3 = p1 + p2;
  p3.display();

  if (p1 == p2) {
    std::cout << "same point";
  }
}
