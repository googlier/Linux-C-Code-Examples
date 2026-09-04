#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

// Singleton Design Pattern
typedef struct {
    int data;
    int count;
    int *elements;
} Set;

Set* create_set() {
    Set *set = (Set*)malloc(sizeof(Set));
    set->count = 0;
    set->elements = (int*)malloc(MAX * sizeof(int));
    return set;
}

int add(Set *set, int value) {
    if (set->count < MAX && !is_member(set, value)) {
        set->elements[set->count++] = value;
        return 1;
    }
    return 0;
}

int is_member(Set *set, int value) {
    for (int i = 0; i < set->count; i++) {
        if (set->elements[i] == value) {
            return 1;
        }
    }
    return 0;
}

void free_set(Set *set) {
    free(set->elements);
    free(set);
}

int main() {
    Set *my_set = create_set();
    add(my_set, 10);
    add(my_set, 20);
    if (is_member(my_set, 10)) {
        printf("10 is a member of the set\n");
    }
    free_set(my_set);
    return 0;
}