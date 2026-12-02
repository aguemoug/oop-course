/*
 * Lecture 8 - 01: The base class
 *
 * A plain class Person, with private data and public methods. In 02 it
 * becomes the BASE class of Student.
 *
 * Expected output:
 *   My name is Ali and I am 33 years old.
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

int main() {
  Person p("Ali", 33);
  p.introduce();
}
