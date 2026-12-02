/*
 * Lab 1 - Exercise 1, Part 1: Observing the program
 *
 * The original procedural program. It compiles and runs without any error,
 * yet its output contains values that make no sense:
 *   - Ahlem's age is -20
 *   - Ali's grade is 24 (grades are out of 20)
 * These are LOGIC (semantic) errors: -20 is a perfectly legal `int` and 24 a
 * legal `float`, so neither the compiler nor the program can detect them.
 *
 * Expected output:
 *   Ali   | age:  18 | grade: 24.00
 *   Omar  | age:  19 | grade:  7.75
 *   Amira | age:  18 | grade: 13.00
 *   Ahlem | age: -20 | grade:  8.50
 *
 *   Average grade: 13.31
 */
#include <stdio.h>
#include <string.h>

// Macros: plain text substitution done by the preprocessor (no type).
#define NB_STUDENTS 4
#define NAME_LEN 10 // room for 9 characters + the final '\0'

// A struct only GROUPS data together. It does not protect it: any piece of
// code can read or write any field directly.
typedef struct {
  char name[NAME_LEN];
  int age;
  float grade;
} Student;

// `const char *` because the function only reads the name. It also lets us
// pass string literals ("Ali"), which are constant in C++.
void init_student(Student *s, const char *name, int age, float grade) {
  // strncpy copies at most NAME_LEN - 1 characters, so a long name is
  // truncated instead of overflowing the array...
  strncpy(s->name, name, NAME_LEN - 1);
  // ...but strncpy does not always add the '\0', so we add it ourselves.
  s->name[NAME_LEN - 1] = '\0';
  // No check at all: any age and any grade are accepted.
  s->age = age;
  s->grade = grade;
}

void print_student(Student *s) {
  printf("%-30s | age: %3d | grade: %5.2f\n", s->name, s->age, s->grade);
}

// An array parameter is really a pointer to its first element: the function
// cannot know the size, so it must be passed separately (n).
void print_all(Student tab[], int n) {
  for (int i = 0; i < n; i++)
    print_student(&tab[i]); // & gives the address expected by print_student
}

float average_grade(Student tab[], int n) {
  float sum = 0.0f;
  for (int i = 0; i < n; i++)
    sum += tab[i].grade;
  return (n > 0) ? sum / n : 0.0f; // avoid a division by zero
}

int main(void) {
  Student students[NB_STUDENTS];
  init_student(&students[0], "Ali", 18, 24);     // invalid grade (> 20)
  init_student(&students[1], "Omar", 19, 7.75);
  init_student(&students[2], "Amira", 18, 13);
  init_student(&students[3], "Ahlem", -20, 8.5); // invalid age (< 1)
  print_all(students, NB_STUDENTS);
  printf("\nAverage grade: %.2f\n", average_grade(students, NB_STUDENTS));
  return 0;
}
