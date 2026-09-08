#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

void insert(Array *arr, int value) {
    if (arr->size < MAX_SIZE) {
        arr->data[arr->size++] = value;
    } else {
        printf("Array is full\n");
    }
}

void shuffle(Array *arr) {
    srand(time(0));
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->data[i];
        arr->data[i] = arr->data[j];
        arr->data[j] = temp;
    }
}

void display(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    Array arr;
    arr.size = 0;

    insert(&arr, 10);
    insert(&arr, 20);
    insert(&arr, 30);
    insert(&arr, 40);
    insert(&arr, 50);

    printf("Original array:\n");
    display(&arr);

    shuffle(&arr);

    printf("Shuffled array:\n");
    display(&arr);

    return 0;
}