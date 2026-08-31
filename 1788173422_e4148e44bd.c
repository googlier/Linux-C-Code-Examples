#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} Vector;

Vector* create_vector(int size) {
    Vector *v = (Vector*)malloc(sizeof(Vector));
    v->data = (int*)malloc(size * sizeof(int));
    v->size = size;
    return v;
}

void fill_vector(Vector *v) {
    srand(time(NULL));
    for(int i = 0; i < v->size; i++) {
        v->data[i] = rand() % 100;
    }
}

void print_vector(Vector *v) {
    for(int i = 0; i < v->size; i++) {
        printf("%d ", v->data[i]);
    }
    printf("\n");
}

int find_max(Vector *v) {
    int max = v->data[0];
    for(int i = 1; i < v->size; i++) {
        if(v->data[i] > max) {
            max = v->data[i];
        }
    }
    return max;
}

void free_vector(Vector *v) {
    free(v->data);
    free(v);
}

int main() {
    Vector *v = create_vector(ARRAY_SIZE);
    fill_vector(v);
    printf("Vector elements: ");
    print_vector(v);
    int max = find_max(v);
    printf("Max element: %d\n", max);
    free_vector(v);
    return 0;
}