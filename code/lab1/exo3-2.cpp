/*
 * Lab 1 - Exercise 3, Q2 and Q3: From struct to class (encapsulation)
 *
 * Replace struct by class, keep print() public and move the validation into
 * public functions setAge(), setGrade() and setName(); add getGrade() const
 * for average_grade(), and let init_student() call the setters. Then try
 * students[1].age = -3; in main(). What happens, and why can the validation
 * no longer be bypassed?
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

// The only difference between struct and class is the default access:
// members of a struct are public by default, members of a class are PRIVATE
// by default. So name, age and grade below are private: only the member
// functions of Student can access them.
class Student {
  char name[NAME_LEN];
  int age;
  float grade;

public: // everything after this label can be used from outside the class
  void print() const {
    printf("%-30s | age: %3d | grade: %5.2f\n", name, age, grade);
  }

  // The bounded copy is now the ONLY way to change the name, so the buffer
  // overflow of Exercise 1 (strcpy into name) is no longer possible.
  void setName(const char *n) {
    strncpy(name, n, NAME_LEN - 1);
    name[NAME_LEN - 1] = '\0';
  }

  // The validation is attached to the data: every change of age goes
  // through this check. (The message uses `name`, so setName() must be
  // called first, as init_student() does.)
  void setAge(int a) {
    if (a < 1 || a > 100) {
      printf("wrong age %d for student: %s\n", a, name);
      exit(-1);
    }
    age = a;
  }

  void setGrade(float g) {
    if (g < 0 || g > 20) {
      printf("wrong grade %.2f for student: %s\n", g, name);
      exit(-1);
    }
    grade = g;
  }

  // average_grade() needs the grades but cannot access them directly any
  // more, because they are private. A getter gives READ-ONLY access.
  // It is const because it does not modify the object.
  float getGrade() const { return grade; }
};

// init_student() is no longer allowed to touch the fields: it goes through
// the object's own public functions, which validate the data.
void init_student(Student &s, const char *name, int age = 18,
                  float grade = 0) {
  s.setName(name);
  s.setAge(age);
  s.setGrade(grade);
}

void print(const Student tab[], int n) {
  for (int i = 0; i < n; i++)
    tab[i].print();
}

float average_grade(const Student tab[], int n) {
  float sum = 0.0f;
  for (int i = 0; i < n; i++)
    sum += tab[i].getGrade(); // tab[i].grade would not compile (private)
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

  // Q2. Uncomment these lines: they no longer compile.
  //   error: 'int Student::age' is private within this context
  // The only way to change age is setAge(), which validates the value, so
  // the check can no longer be bypassed. The same goes for the strcpy() of
  // Exercise 1: name is private too.
  // students[1].age = -3;
  // strcpy(students[2].name, "Boubakri Taki eddin");
  //
  // An invalid value can still be passed to a setter, but it is caught at
  // run time:
  // students[1].setAge(-3); // -> wrong age -3 for student: Omar

  // Q3. Still possible: forgetting to call init_student(). The object is
  // then left uninitialized (garbage name, age and grade). Making
  // initialization automatic is the role of CONSTRUCTORS.
  return 0;
}
