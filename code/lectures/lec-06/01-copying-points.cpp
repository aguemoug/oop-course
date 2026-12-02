/*
 * Lecture 6 - 01: Copying objects
 *
 * Three ways to give an object the state of another one:
 *   - by hand: create p2, then copy the values with setters (tedious);
 *   - the COPY CONSTRUCTOR: creates a NEW object from an existing one.
 *     Called by  Point p3 = p1;  and  Point p4(p1);  (two syntaxes);
 *   - the COPY ASSIGNMENT OPERATOR: copies into an object that ALREADY
 *     exists:  p5 = p1;
 * Point does not define them: the compiler generates both, and they copy
 * the members one by one. For a Point (two ints) that is exactly right.
 * 02 shows when it is not.
 *
 * Expected output:
 *   P1 : X:10 Y:20
 *   P2 : X:10 Y:20
 *   P3 : X:10 Y:20
 *   P4 : X:10 Y:20
 *   P5 : X:10 Y:20
 */
#include <iostream>

class Point {
  int x;
  int y;

public:
  Point(int x = 0, int y = 0) : x(x), y(y) {}
  void setPos(int x, int y) {
    this->x = x; // this->x is the member, x is the parameter
    this->y = y;
  }
  int getX() { return x; }
  int getY() { return y; }
  void display() { std::cout << "X:" << x << " Y:" << y << "\n"; }
};

int main() {
  Point p1(10, 20);
  std::cout << "P1 : ";
  p1.display();

  Point p2;                        // created with the default arguments (0, 0)
  p2.setPos(p1.getX(), p1.getY()); // manually copying the state of p1 into p2
  std::cout << "P2 : ";
  p2.display();

  Point p3 = p1; // creating p3 as a copy of p1: copy constructor
  std::cout << "P3 : ";
  p3.display();

  Point p4(p1); // creating p4 as a copy of p1: copy constructor (syntax 2)
  std::cout << "P4 : ";
  p4.display();

  Point p5;
  p5 = p1; // p5 already exists: copy assignment operator
  std::cout << "P5 : ";
  p5.display();
}
