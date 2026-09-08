#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *data;
    int size;
} Vector;

Vector *create_vector(int size) {
    Vector *v = (Vector *)malloc(sizeof(Vector));
    v->data = (int *)malloc(size * sizeof(int));
    v->size = size;
    return v;
}

void init_vector(Vector *v, int value) {
    for (int i = 0; i < v->size; i++) {
        v->data[i] = value;
    }
}

void print_vector(Vector *v) {
    for (int i = 0; i < v->size; i++) {
        printf("%d ", v->data[i]);
    }
    printf("\n");
}

void destroy_vector(Vector *v) {
    free(v->data);
    free(v);
}

int main() {
    srand(time(NULL));
    int size = rand() % SIZE + 1;
    Vector *v = create_vector(size);
    init_vector(v, rand() % 100);
    print_vector(v);
    destroy_vector(v);
    return 0;
}