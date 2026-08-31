#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} Vector;

void Vector_Init(Vector *vec, int size) {
    vec->size = size;
    vec->data = (int *)malloc(size * sizeof(int));
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        vec->data[i] = rand() % 100;
    }
}

void Vector_Free(Vector *vec) {
    free(vec->data);
}

void Vector_Sort(Vector *vec) {
    for (int i = 0; i < vec->size - 1; i++) {
        for (int j = i + 1; j < vec->size; j++) {
            if (vec->data[i] > vec->data[j]) {
                int temp = vec->data[i];
                vec->data[i] = vec->data[j];
                vec->data[j] = temp;
            }
        }
    }
}

void Vector_Print(Vector *vec) {
    for (int i = 0; i < vec->size; i++) {
        printf("%d ", vec->data[i]);
    }
    printf("\n");
}

int main() {
    Vector vec;
    Vector_Init(&vec, ARRAY_SIZE);
    printf("Original Vector: ");
    Vector_Print(&vec);
    Vector_Sort(&vec);
    printf("Sorted Vector: ");
    Vector_Print(&vec);
    Vector_Free(&vec);
    return 0;
}