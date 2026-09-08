#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int array[SIZE];
    int length;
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

Array* create_array() {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->length = SIZE;
    for (int i = 0; i < SIZE; i++) {
        arr->array[i] = i;
    }
    shuffle(arr->array, SIZE);
    return arr;
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->length; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

int main() {
    Array *arr = create_array();
    print_array(arr);
    free(arr);
    return 0;
}