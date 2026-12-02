/*
 * Lecture 7 - 02: Operators on our own classes
 *
 * We would like to write p1 + p2, p1 == p2, p1++ or p1-- with Points, as
 * with ints. The compiler cannot know what they mean for a Point: without
 * operator functions, every one of these lines is an error.
 * This file does not compile, on purpose. 03 defines + and ==, 04 defines
 * ++ and --.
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
};

int main() {
  Point p1(10, 20);
  Point p2(30, 70);

  p1--; // ERROR: no operator--(int)
  p2++; // ERROR: no operator++(int)

  auto p3 = p1 + p2; // ERROR: no operator+

  if (p1 == p2) { // ERROR: no operator==
    std::cout << "same point";
  }
}
