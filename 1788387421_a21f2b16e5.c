#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int size;
} Set;

Set* create_set() {
    Set* set = (Set*)malloc(sizeof(Set));
    set->size = 0;
    return set;
}

void add(Set* set, int value) {
    if (set->size < MAX_NUM) {
        set->data[set->size++] = value;
    }
}

int find(Set* set, int value) {
    for (int i = 0; i < set->size; i++) {
        if (set->data[i] == value) {
            return 1;
        }
    }
    return 0;
}

void free_set(Set* set) {
    free(set);
}

int main() {
    srand(time(NULL));
    Set* set = create_set();

    for (int i = 0; i < 10; i++) {
        int value = rand() % 100;
        add(set, value);
    }

    int target = rand() % 100;
    if (find(set, target)) {
        printf("Value %d found in set\n", target);
    } else {
        printf("Value %d not found in set\n", target);
    }

    free_set(set);
    return 0;
}