/*
 * Lab 2 - Exercise 1: Limits of the procedural approach
 *
 * A counter implemented the procedural way: a struct for the data and
 * separate (free) functions that work on it.
 *
 * Q1. Expected output:
 *   -7
 * Neither the compiler nor the program complains: a counter with a negative
 * value is accepted without any error.
 *
 * Q2. The three problems of the procedural implementation (Lecture 3):
 *   1. Data and operations are separated: the functions are independent of
 *      the data, which must be passed as an argument on every call.
 *   2. No data protection: the data can be changed in an uncontrolled way.
 *   3. No initialization guarantee: the data can be used uninitialized.
 */
#include <stdio.h>

typedef struct {
  int value;
} Counter;

// Q4. Problem 1 (data and operations separated): nothing ties these
// functions to Counter. Each one must receive the counter as a parameter,
// so every call has to pass &c1 or &c2 explicitly.
void counter_init(Counter *c) { c->value = 0; }
void counter_inc(Counter *c) { c->value++; }
int counter_get(const Counter *c) { return c->value; }

int main(void) {
  Counter c1, c2; // declared but NOT initialized: their values are garbage
  counter_init(&c1);
  counter_inc(&c1);

  // (a) Q3. No initialization guarantee: c2 was never passed to
  // counter_init(), so we increment an undefined value. Nothing forces the
  // programmer to call the init function.
  counter_inc(&c2);

  // (b) Q3. No data protection: any code can write any value into the
  // field, even one that makes no sense for a counter.
  c1.value = -7;

  printf("%d\n", counter_get(&c1)); // prints -7
  return 0;
}
