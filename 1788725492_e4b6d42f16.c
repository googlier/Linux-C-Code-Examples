#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *data;
    int size;
    int capacity;
} Vector;

Vector* create_vector(int initial_capacity) {
    Vector *v = malloc(sizeof(Vector));
    v->data = malloc(initial_capacity * sizeof(int));
    v->size = 0;
    v->capacity = initial_capacity;
    return v;
}

void vector_push_back(Vector *v, int value) {
    if (v->size == v->capacity) {
        v->capacity *= 2;
        v->data = realloc(v->data, v->capacity * sizeof(int));
    }
    v->data[v->size++] = value;
}

void vector_free(Vector *v) {
    free(v->data);
    free(v);
}

int main() {
    srand(time(NULL));
    Vector *vec = create_vector(5);

    for (int i = 0; i < 10; i++) {
        vector_push_back(vec, rand() % 100);
    }

    printf("Vector elements: ");
    for (int i = 0; i < vec->size; i++) {
        printf("%d ", vec->data[i]);
    }
    printf("\n");

    vector_free(vec);

    return 0;
}