/*
 * Lecture 10 - 01: Multilevel inheritance and constructor chaining
 *
 * MasterStudent derives from Student, which derives from Person. Each
 * constructor calls the constructor of its DIRECT base, so creating a
 * MasterStudent runs three constructors, from the top of the hierarchy
 * down: Person, Student, MasterStudent. The destructors run in the REVERSE
 * order.
 *
 * Expected output:
 *   Person constructor: Ahmed
 *   Student constructor: 1001345556
 *   Master Student constructor: 1001345556
 *   Master Student destructor called
 *   Student destructor called
 *   Person destructor called
 */
#include <iostream>
#include <string>

class Person {
public:
  Person(const std::string &name) {
    std::cout << "Person constructor: " << name << '\n';
  }
  ~Person() { std::cout << "Person destructor called\n"; }
};

class Student : public Person {
public:
  Student(const std::string &name, int id) : Person(name) {
    std::cout << "Student constructor: " << id << '\n';
  }
  ~Student() { std::cout << "Student destructor called\n"; }
};

class MasterStudent : public Student {
public:
  // Only the DIRECT base is called; Student(...) in turn calls Person(...).
  MasterStudent(const std::string &name, int id) : Student(name, id) {
    std::cout << "Master Student constructor: " << id << '\n';
  }
  ~MasterStudent() { std::cout << "Master Student destructor called\n"; }
};

int main() {
  MasterStudent s("Ahmed", 1001345556);
} // destructors: MasterStudent, Student, Person
