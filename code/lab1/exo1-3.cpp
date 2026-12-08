/*
 * Lab 1 - Exercise 1, Part 3: The limits of validation
 *
 * The data passed to init_student() are now valid, but main() modifies the
 * students DIRECTLY, without going through init_student(). Nothing stops it.
 *
 * Expected output (the corrupted values depend on the platform):
 *   Ali                 | age:  18 | grade: 57.50
 *   Omar                | age:  -3 | grade:  7.75
 *   Boubakri Taki eddin | age: 1684349033 | grade:  0.00
 *   Ahlem               | age:  20 | grade:  8.50
 *
 *   Average grade: 18.44
 *
 * Lessons:
 *   - A struct protects nothing: its fields are accessible from everywhere
 *     and accept any value of their type.
 *   - init_student() is just a function the programmer must remember to
 *     call. The validation is separate from the data, and a direct
 *     assignment bypasses it.
 *   - strcpy() overflows `name` (BUFFER OVERFLOW, undefined behavior) and
 *     silently corrupts the other fields of the same student.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define NB_STUDENTS 4
#define NAME_LEN 10
typedef struct {
  char name[NAME_LEN];
  int age;
  float grade;
} Student;

void init_student(Student *s, const char *name, int age, float grade) {
  strncpy(s->name, name, NAME_LEN - 1);
  s->name[NAME_LEN - 1] = '\0';

  if (age < 1 || age > 100) {
    printf("wrong age %d for student: %s\n", age, name);
    exit(-1);
  }
  if (grade < 0 || grade > 20) {
    printf("wrong grade %.2f for student: %s\n", grade, name);
    exit(-1);
  }
  s->age = age;
  s->grade = grade;
}

void print_student(Student *s) {
  printf("%-30s | age: %3d | grade: %5.2f\n", s->name, s->age, s->grade);
}

void print_all(Student tab[], int n) {
  for (int i = 0; i < n; i++)
    print_student(&tab[i]);
}

float average_grade(Student tab[], int n) {
  float sum = 0.0f;
  for (int i = 0; i < n; i++)
    sum += tab[i].grade;
  return (n > 0) ? sum / n : 0.0f;
}

int main(void) {
  Student students[NB_STUDENTS];
  // Corrected values from Part 2: init_student() accepts all of them.
  init_student(&students[0], "Ali", 18, 20);
  init_student(&students[1], "Omar", 19, 7.75);
  init_student(&students[2], "Amira", 18, 13);
  init_student(&students[3], "Ahlem", 20, 8.5);

  // Direct writes: they never call init_student(), so they are not checked.
  students[0].grade = 57.5f; // invalid grade, accepted
  students[1].age = -3;      // invalid age, accepted

  // strcpy() does not know the size of the destination: it copies 20 bytes
  // (19 characters + '\0') into the 10 bytes of `name`. The extra bytes
  // overwrite the next fields of students[2] (padding, age, grade).
  // Neither the compiler nor the program reports anything.
  strcpy(students[2].name, "Boubakri Taki eddin");

  print_all(students, NB_STUDENTS);
  printf("\nAverage grade: %.2f\n", average_grade(students, NB_STUDENTS));
  return 0;
}
