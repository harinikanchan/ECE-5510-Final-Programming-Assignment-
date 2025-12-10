#include <stdlib.h>
#include <stdio.h>
#include <omp.h>
#include "../include/stack.h"

// Create lock-based stack
stack_lock_t* stack_lock_create(void) {
    stack_lock_t* s = (stack_lock_t*)malloc(sizeof(stack_lock_t));
    if (!s) {
        fprintf(stderr, "Failed to allocate stack\n");
        exit(1);
    }
    s->top = NULL;
    omp_init_lock(&s->lock);
    return s;
}

// Push operation (lock-based)
void stack_lock_push(stack_lock_t* s, int value) {
    node_t* node = (node_t*)malloc(sizeof(node_t));
    if (!node) {
        fprintf(stderr, "Failed to allocate node\n");
        exit(1);
    }
    node->value = value;
    
    omp_set_lock(&s->lock);
    node->next = s->top;
    s->top = node;
    omp_unset_lock(&s->lock);
}

// Pop operation (lock-based)
bool stack_lock_pop(stack_lock_t* s, int* value) {
    omp_set_lock(&s->lock);
    
    if (s->top == NULL) {
        omp_unset_lock(&s->lock);
        return false;
    }
    
    node_t* old_top = s->top;
    *value = old_top->value;
    s->top = old_top->next;
    
    omp_unset_lock(&s->lock);
    
    free(old_top);
    return true;
}

// Destroy stack
void stack_lock_destroy(stack_lock_t* s) {
    int value;
    while (stack_lock_pop(s, &value)) {
        // Free all nodes
    }
    omp_destroy_lock(&s->lock);
    free(s);
}
