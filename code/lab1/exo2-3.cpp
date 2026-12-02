/*
 * Lab 1 - Exercise 2, Part 3: Overloading and default arguments
 *
 * Starting point: exo2-1-2.cpp.
 *
 * Expected output:
 *   Ali   | age:  18 | grade: 20.00
 *   Omar  | age:  19 | grade:  7.75
 *   Amira | age:  17 | grade:  0.00
 *   Ahlem | age:  18 | grade:  0.00
 *
 *   Average grade: 6.94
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
};

// Q7. Default arguments: if the caller omits the age and/or the grade, the
// compiler fills in 18 and/or 0.
// Arguments are matched from left to right, so default arguments must come
// LAST: once a parameter has a default value, all the following ones must
// have one too. Otherwise the compiler could not tell which argument was
// omitted.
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

// Q6. OVERLOADING: both functions are called print(). This is allowed in C++
// because their parameter lists differ:
//   print(const Student &)        -> prints one student
//   print(const Student[], int)   -> prints an array of students
// At compile time, the compiler picks the version that matches the number
// and types of the arguments. In C a name designates only one function, so
// this would not compile.
void print(const Student &s) {
  printf("%-30s | age: %3d | grade: %5.2f\n", s.name, s.age, s.grade);
}

void print(const Student tab[], int n) {
  for (int i = 0; i < n; i++)
    print(tab[i]); // one Student argument -> calls print(const Student &)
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
  init_student(students[2], "Amira", 17); // grade = 0 (default)
  init_student(students[3], "Ahlem");     // age = 18, grade = 0 (defaults)

  print(students, NB_STUDENTS); // two arguments -> calls the array version
  printf("\nAverage grade: %.2f\n", average_grade(students, NB_STUDENTS));
  return 0;
}
