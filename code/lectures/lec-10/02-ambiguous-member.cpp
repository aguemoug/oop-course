/*
 * Lecture 10 - 02: Ambiguity in multiple inheritance
 *
 * TeachingAssistant inherits from BOTH Student and Employee, and both
 * define display(). In assistant.display(), the compiler cannot choose
 * between Student::display() and Employee::display(): the call is
 * AMBIGUOUS. This file does not compile, on purpose.
 * Fixes: name the base class in the call, assistant.Student::display(); or
 * better, define display() in TeachingAssistant and call both versions
 * from it.
 */
#include <iostream>

class Student {
public:
  void display() const { std::cout << "Student information\n"; }
};

class Employee {
public:
  void display() const { std::cout << "Employee information\n"; }
};

class TeachingAssistant : public Student, public Employee {};

int main() {
  TeachingAssistant assistant;

  assistant.display(); // ERROR: ambiguous
}
