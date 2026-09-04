#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int array[MAX];
    int size;
} Array;

void insert(Array *arr, int value) {
    if (arr->size < MAX) {
        arr->array[arr->size++] = value;
    }
}

int remove_last(Array *arr) {
    if (arr->size > 0) {
        return arr->array[--arr->size];
    }
    return -1;
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Array arr;
    arr.size = 0;

    for (int i = 0; i < 10; i++) {
        insert(&arr, rand() % 100);
    }

    printf("Original array: ");
    print_array(&arr);

    for (int i = 0; i < 5; i++) {
        int removed = remove_last(&arr);
        printf("Removed: %d\n", removed);
    }

    printf("Modified array: ");
    print_array(&arr);

    return 0;
}