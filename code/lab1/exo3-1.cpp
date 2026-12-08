/*
 * Lab 1 - Exercise 3, Q1: Member functions
 *
 * Starting point: exo2-3.cpp. The function that prints ONE student moves
 * inside Student and becomes a member function.
 *
 * Expected output:
 *   Ali   | age:  18 | grade: 20.00
 *   Omar  | age:  19 | grade:  7.75
 *   Amira | age:  18 | grade: 13.00
 *   Ahlem | age:  20 | grade:  8.50
 *
 *   Average grade: 12.31
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

constexpr int NB_STUDENTS = 4;
constexpr int NAME_LEN = 10;

struct Student {
  char name[NAME_LEN];
  int age;
  float grade;

  // print() is now part of Student. The `const Student &s` parameter has
  // disappeared: the function is called ON an object (students[i].print())
  // and receives that object's address implicitly through the hidden pointer
  // `this`. Inside, `name` means this->name, `age` means this->age, etc.
  //
  // `const` after the parentheses promises that print() does not modify the
  // object. Without it, the array version of print() below does not compile,
  // because its elements are const:
  //   error: passing 'const Student' as 'this' argument discards qualifiers
  void print() const {
    printf("%-30s | age: %3d | grade: %5.2f\n", name, age, grade);
  }
};

void init_student(Student &s, const char *name, int age = 18, float grade = 0) {
  strncpy(s.name, name, NAME_LEN - 1);
  s.name[NAME_LEN - 1] = '\0';

  if (age < 1 || age > 100) {
    printf("wrong age %d for student: %s\n", age, name);
    exit(-1);
  }
  if (grade < 0 || grade > 20) {
    printf("wrong grade %.2f for student: %s\n", grade, name);
    exit(-1);
  }
  s.age = age;
  s.grade = grade;
}

// The free function that prints the whole array stays outside the struct.
void print(const Student tab[], int n) {
  for (int i = 0; i < n; i++)
    tab[i].print(); // call the member function on the student at index i
}

float average_grade(const Student tab[], int n) {
  float sum = 0.0f;
  for (int i = 0; i < n; i++)
    sum += tab[i].grade;
  return (n > 0) ? sum / n : 0.0f;
}

int main(void) {
  Student students[NB_STUDENTS];
  init_student(students[0], "Ali", 18, 20);
  init_student(students[1], "Omar", 19, 7.75);
  init_student(students[2], "Amira", 18, 13);
  init_student(students[3], "Ahlem", 20, 8.5);

  print(students, NB_STUDENTS);
  printf("\nAverage grade: %.2f\n", average_grade(students, NB_STUDENTS));

  // Still a struct: everything is public, so this is still accepted.
  // students[1].age = -3;
  return 0;
}
