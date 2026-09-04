#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

void shuffle(int *array, size_t n) {
    if (n > 1) {
        srand(time(NULL));
        for (size_t i = n - 1; i > 0; i--) {
            size_t j = (size_t)rand() % (i + 1);
            int t = array[j];
            array[j] = array[i];
            array[i] = t;
        }
    }
}

Array* create_array(int size) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->size = size;
    shuffle(arr->data, size);
    return arr;
}

void print_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    int size = 10;
    Array* arr = create_array(size);
    print_array(arr);
    free(arr);
    return 0;
}