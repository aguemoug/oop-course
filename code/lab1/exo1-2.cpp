/*
 * Lab 1 - Exercise 1, Part 2: Implementing data validation
 *
 * init_student() now checks the data and stops the program (exit) when a
 * value is invalid:
 *   - the age must be between 1 and 100
 *   - the grade must be between 0 and 20
 *
 * Expected output (the program stops at the FIRST invalid value):
 *   wrong grade 24.00 for student: Ali
 * After correcting Ali's grade, it stops at:
 *   wrong age -20 for student: Ahlem
 * The program only runs to the end once all the data in main() are valid
 * (see exo1-3.cpp for the corrected values).
 */
#include <stdio.h>
#include <stdlib.h> // exit()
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

  // Validation: reject values that are legal for the C type but meaningless
  // for a student.
  if (age < 1 || age > 100) {
    printf("wrong age %d for student: %s\n", age, name);
    exit(-1); // stop the whole program with an error code
  }
  if (grade < 0 || grade > 20) {
    printf("wrong grade %.2f for student: %s\n", grade, name);
    exit(-1);
  }
  // We only get here if both values are valid.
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
  init_student(&students[0], "Ali", 18, 24); // stops here: grade 24 > 20
  init_student(&students[1], "Omar", 19, 7.75);
  init_student(&students[2], "Amira", 18, 13);
  init_student(&students[3], "Ahlem", -20, 8.5); // then here: age -20 < 1
  print_all(students, NB_STUDENTS);
  printf("\nAverage grade: %.2f\n", average_grade(students, NB_STUDENTS));
  return 0;
}
