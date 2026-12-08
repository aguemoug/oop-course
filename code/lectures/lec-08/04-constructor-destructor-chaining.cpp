/*
 * Lecture 8 - 04: Constructor and destructor chaining
 *
 * Creating a Student runs TWO constructors and destroying it TWO
 * destructors:
 *   - constructors run base -> derived: Person first (the base part must
 *     exist before the derived part is built on it), then Student;
 *   - destructors run derived -> base, the REVERSE order.
 * `virtual` on ~Person: see the lecture's note on virtual destructors. It
 * matters when a derived object is deleted through a pointer to its base
 * class; `override` on ~Student checks that the base destructor is
 * virtual. `explicit` forbids the implicit conversion string -> Person.
 *
 * Expected output:
 *   Person constructor: Ahmed
 *   Student constructor: 1001
 *   Student destructor: 1001
 *   Person destructor: Ahmed
 */
#include <iostream>
#include <string>

class Person {
public:
  explicit Person(const std::string &name) : name_(name) {
    std::cout << "Person constructor: " << name_ << '\n';
  }

  virtual ~Person() { std::cout << "Person destructor: " << name_ << '\n'; }

private:
  std::string name_;
};

class Student : public Person {
public:
  Student(const std::string &name, int id) : Person(name), id_(id) {
    std::cout << "Student constructor: " << id_ << '\n';
  }

  ~Student() override { std::cout << "Student destructor: " << id_ << '\n'; }

private:
  int id_;
};

int main() {
  Student s("Ahmed", 1001); // Person(), then Student()
} // ~Student(), then ~Person()
