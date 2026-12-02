/*
 * Lecture 10 - 03: The diamond problem
 *
 *            Person
 *           /      \
 *      Student    Employee
 *           \      /
 *      TeachingAssistant
 *
 * Student and Employee each contain a Person part, so a TeachingAssistant
 * contains TWO Person subobjects, and therefore two `name` members. In
 * st.name the compiler cannot tell which one is meant: the access is
 * AMBIGUOUS. This file does not compile, on purpose.
 * Fix: VIRTUAL inheritance (class Student : virtual public Person, and the
 * same for Employee): all the paths then share a single Person.
 */
#include <string>

class Person {
public:
  std::string name;
};

class Student : public Person {};

class Employee : public Person {};

class TeachingAssistant : public Student, public Employee {};

int main() {
  TeachingAssistant st;
  st.name = "Ali"; // ERROR: which name? Student's Person or Employee's?
}
