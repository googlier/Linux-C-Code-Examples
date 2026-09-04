#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node** nodes;
    int size;
    int capacity;
} Set;

void initSet(Set* set, int initialCapacity) {
    set->nodes = (Node**)malloc(initialCapacity * sizeof(Node*));
    set->size = 0;
    set->capacity = initialCapacity;
}

void add(Set* set, Node* node) {
    if (set->size == set->capacity) {
        set->capacity *= 2;
        set->nodes = (Node**)realloc(set->nodes, set->capacity * sizeof(Node*));
    }
    set->nodes[set->size++] = node;
}

void printSet(Set* set) {
    printf("{");
    for (int i = 0; i < set->size; i++) {
        printf("%d", set->nodes[i]->value);
        if (i < set->size - 1) {
            printf(", ");
        }
    }
    printf("}\n");
}

void freeSet(Set* set) {
    for (int i = 0; i < set->size; i++) {
        free(set->nodes[i]);
    }
    free(set->nodes);
}

int main() {
    srand(time(NULL));
    Set set;
    initSet(&set, 5);

    for (int i = 0; i < 10; i++) {
        Node* node = (Node*)malloc(sizeof(Node));
        node->value = rand() % 100;
        add(&set, node);
    }

    printSet(&set);

    freeSet(&set);

    return 0;
}