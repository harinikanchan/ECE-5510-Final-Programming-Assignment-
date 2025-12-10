#ifndef STACK_H
#define STACK_H

#include <stdatomic.h>
#include <stdbool.h>
#include <omp.h>

// Stack node structure
typedef struct node {
    int value;
    struct node* next;
} node_t;

// Sequential stack
typedef struct {
    node_t* top;
} stack_seq_t;

// Lock-based stack using OpenMP locks
typedef struct {
    node_t* top;
    omp_lock_t lock;
} stack_lock_t;

// Lock-free stack using atomic operations
typedef struct {
    _Atomic(node_t*) top;
} stack_lockfree_t;

// Sequential stack operations
stack_seq_t* stack_seq_create(void);
void stack_seq_push(stack_seq_t* s, int value);
bool stack_seq_pop(stack_seq_t* s, int* value);
void stack_seq_destroy(stack_seq_t* s);

// Lock-based stack operations
stack_lock_t* stack_lock_create(void);
void stack_lock_push(stack_lock_t* s, int value);
bool stack_lock_pop(stack_lock_t* s, int* value);
void stack_lock_destroy(stack_lock_t* s);

// Lock-free stack operations
stack_lockfree_t* stack_lockfree_create(void);
void stack_lockfree_push(stack_lockfree_t* s, int value);
bool stack_lockfree_pop(stack_lockfree_t* s, int* value);
void stack_lockfree_destroy(stack_lockfree_t* s);

#endif
