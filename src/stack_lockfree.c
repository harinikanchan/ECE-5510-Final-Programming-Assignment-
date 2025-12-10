#include <stdlib.h>
#include <stdio.h>
#include <stdatomic.h>
#include "../include/stack.h"

// Create lock-free stack
stack_lockfree_t* stack_lockfree_create(void) {
    stack_lockfree_t* s = (stack_lockfree_t*)malloc(sizeof(stack_lockfree_t));
    if (!s) {
        fprintf(stderr, "Failed to allocate stack\n");
        exit(1);
    }
    atomic_init(&s->top, NULL);
    return s;
}

// Push operation 
void stack_lockfree_push(stack_lockfree_t* s, int value) {
    node_t* node = (node_t*)malloc(sizeof(node_t));
    if (!node) {
        fprintf(stderr, "Failed to allocate node\n");
        exit(1);
    }
    node->value = value;
    
    node_t* old_top;
    do {
        old_top = atomic_load_explicit(&s->top, memory_order_acquire);
        node->next = old_top;
    } while (!atomic_compare_exchange_weak_explicit(
        &s->top, &old_top, node,
        memory_order_release, memory_order_acquire));
}

// Pop operation 
bool stack_lockfree_pop(stack_lockfree_t* s, int* value) {
    node_t* old_top;
    node_t* new_top;
    
    do {
        old_top = atomic_load_explicit(&s->top, memory_order_acquire);
        if (old_top == NULL) {
            return false;
        }
        new_top = old_top->next;
        *value = old_top->value;  // Read value BEFORE CAS succeeds
    } while (!atomic_compare_exchange_weak_explicit(
        &s->top, &old_top, new_top,
        memory_order_release, memory_order_acquire));
    
    return true;
}

// Destroy stack
void stack_lockfree_destroy(stack_lockfree_t* s) {
    int value;
    while (stack_lockfree_pop(s, &value)) {
        // Free all nodes
    }
    free(s);
}
