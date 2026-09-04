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
    for (int i = 0; i < size; i++) {
        v->data[i] = rand() % 100;
    }
    return v;
}

void print_vector(Vector *v) {
    for (int i = 0; i < v->size; i++) {
        printf("%d ", v->data[i]);
    }
    printf("\n");
}

int find_max(Vector *v) {
    int max = v->data[0];
    for (int i = 1; i < v->size; i++) {
        if (v->data[i] > max) {
            max = v->data[i];
        }
    }
    return max;
}

void destroy_vector(Vector *v) {
    free(v->data);
    free(v);
}

int main() {
    srand(time(NULL));
    Vector *v = create_vector(SIZE);
    print_vector(v);
    int max = find_max(v);
    printf("Max value: %d\n", max);
    destroy_vector(v);
    return 0;
}