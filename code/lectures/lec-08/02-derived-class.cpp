/*
 * Lecture 8 - 02: A derived class
 *
 * A Student IS A Person with a student ID: `class Student : public Person`.
 * Student INHERITS all the members of Person (name, age, getName(),
 * introduce(), ...) and adds its own (studentID, study()).
 *   - name and age are private in Person: Student cannot touch them
 *     directly, so its constructor passes them to the Person constructor in
 *     its initializer list, and study() uses the public getName();
 *   - s.introduce() calls the inherited method.
 *
 * Expected output:
 *   My name is Ali and I am 33 years old.
 *   My name is Ahmed and I am 77 years old.
 *   Ahmed is studying.
 */
#include <iostream>
#include <string>

class Person {
private:
  std::string name;
  int age;

public:
  Person(const std::string &name, int age) : name(name), age(age) {}

  std::string getName() const { return name; }
  int getAge() const { return age; }

  void introduce() const {
    std::cout << "My name is " << name << " and I am " << age
              << " years old.\n";
  }
};

class Student : public Person {
private:
  int studentID;

public:
  // The base part is built first, by the Person constructor.
  Student(std::string name, int age, int id)
      : Person(name, age), studentID(id) {}

  void study() const { std::cout << getName() << " is studying.\n"; }
};

int main() {
  Person p("Ali", 33);
  p.introduce();
  Student s("Ahmed", 77, 787);
  s.introduce(); // inherited from Person
  s.study();     // defined in Student
}
