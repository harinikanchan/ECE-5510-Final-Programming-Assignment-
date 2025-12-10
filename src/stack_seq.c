#include <stdlib.h>
#include <stdio.h>
#include "../include/stack.h"

// Create sequential stack
stack_seq_t* stack_seq_create(void) {
    stack_seq_t* s = (stack_seq_t*)malloc(sizeof(stack_seq_t));
    if (!s) {
        fprintf(stderr, "Failed to allocate stack\n");
        exit(1);
    }
    s->top = NULL;
    return s;
}

// Push operation (sequential)
void stack_seq_push(stack_seq_t* s, int value) {
    node_t* node = (node_t*)malloc(sizeof(node_t));
    if (!node) {
        fprintf(stderr, "Failed to allocate node\n");
        exit(1);
    }
    node->value = value;
    node->next = s->top;
    s->top = node;
}

// Pop operation (sequential)
bool stack_seq_pop(stack_seq_t* s, int* value) {
    if (s->top == NULL) {
        return false;
    }
    
    node_t* old_top = s->top;
    *value = old_top->value;
    s->top = old_top->next;
    free(old_top);
    return true;
}

// Destroy stack
void stack_seq_destroy(stack_seq_t* s) {
    int value;
    while (stack_seq_pop(s, &value)) {
        // Free all nodes
    }
    free(s);
}
