/*
 * Lab 1 - Exercise 2, Parts 1 and 2: Moving to C++
 *
 * Starting point: the validated program of Exercise 1 (exo1-3.cpp without
 * the lines added in Part 3), compiled as C++.
 *
 * Part 1: typed constants (constexpr) and struct without typedef.
 * Part 2: references and const parameters.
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

// Q1. Typed constants instead of #define.
// Advantages over a macro: the compiler checks their type, they respect
// scopes, the debugger can see them, and there is no blind text substitution.
constexpr int NB_STUDENTS = 4;
constexpr int NAME_LEN = 10;

// Q2. In C++ the name of a struct is already a type name: no typedef needed.
struct Student {
  char name[NAME_LEN];
  int age;
  float grade;
};

// Q3. `Student &s` is a REFERENCE: an alias of the caller's variable.
// The compiler passes the address implicitly, so the caller writes
// init_student(students[0], ...) without &, and the body uses `.` instead of
// `->`. Unlike a pointer, a reference must be initialized, cannot be null
// and cannot be made to refer to another object.
// No `const` on s: this function MODIFIES the student.
void init_student(Student &s, const char *name, int age, float grade) {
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

// Q4. `const Student &s`: passed by reference (no copy) but READ-ONLY.
// Adding `s.age = 0;` here gives a COMPILE-TIME error:
//   error: assignment of member 'Student::age' in read-only object
void print_student(const Student &s) {
  // s.age = 0;  // uncomment to see the error
  printf("%-30s | age: %3d | grade: %5.2f\n", s.name, s.age, s.grade);
}

// Q5. Functions that only READ their parameter take it as const:
// print_student(), print_all() and average_grade().
// init_student() modifies its parameter, so it cannot be const.
void print_all(const Student tab[], int n) {
  for (int i = 0; i < n; i++)
    print_student(tab[i]); // reference parameter: no & needed
}

float average_grade(const Student tab[], int n) {
  float sum = 0.0f;
  for (int i = 0; i < n; i++)
    sum += tab[i].grade;
  return (n > 0) ? sum / n : 0.0f;
}

int main(void) {
  Student students[NB_STUDENTS];
  init_student(students[0], "Ali", 18, 20); // no & thanks to the reference
  init_student(students[1], "Omar", 19, 7.75);
  init_student(students[2], "Amira", 18, 13);
  init_student(students[3], "Ahlem", 20, 8.5);

  print_all(students, NB_STUDENTS);
  printf("\nAverage grade: %.2f\n", average_grade(students, NB_STUDENTS));
  return 0;
}
