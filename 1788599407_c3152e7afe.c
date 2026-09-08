#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int size;
    int capacity;
} Vector;

Vector* vector_create(int capacity) {
    Vector* vec = (Vector*)malloc(sizeof(Vector));
    vec->nodes = (Node*)malloc(capacity * sizeof(Node));
    vec->size = 0;
    vec->capacity = capacity;
    return vec;
}

void vector_push_back(Vector* vec, int value) {
    if (vec->size == vec->capacity) {
        vec->capacity *= 2;
        vec->nodes = (Node*)realloc(vec->nodes, vec->capacity * sizeof(Node));
    }
    vec->nodes[vec->size].value = value;
    vec->size++;
}

int vector_get(Vector* vec, int index) {
    if (index < 0 || index >= vec->size) {
        printf("Index out of bounds\n");
        exit(1);
    }
    return vec->nodes[index].value;
}

void vector_free(Vector* vec) {
    free(vec->nodes);
    free(vec);
}

int main() {
    srand(time(NULL));
    Vector* vec = vector_create(10);
    for (int i = 0; i < 10; i++) {
        vector_push_back(vec, rand() % 100);
    }

    printf("Vector elements: ");
    for (int i = 0; i < vec->size; i++) {
        printf("%d ", vector_get(vec, i));
    }
    printf("\n");

    vector_free(vec);
    return 0;
}