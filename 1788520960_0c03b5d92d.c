#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

typedef struct {
    int data[MAX];
    int size;
} Array;

Array* createArray() {
    Array* array = (Array*)malloc(sizeof(Array));
    array->size = 0;
    return array;
}

void insert(Array* array, int value) {
    if (array->size < MAX) {
        array->data[array->size++] = value;
    }
}

void shuffleArray(Array* array) {
    for (int i = array->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array->data[i];
        array->data[i] = array->data[j];
        array->data[j] = temp;
    }
}

int findMax(Array* array) {
    if (array->size == 0) {
        return -1;
    }
    int max = array->data[0];
    for (int i = 1; i < array->size; i++) {
        if (array->data[i] > max) {
            max = array->data[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));
    Array* array = createArray();
    insert(array, 5);
    insert(array, 3);
    insert(array, 8);
    insert(array, 1);
    insert(array, 9);

    printf("Original array: ");
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");

    shuffleArray(array);

    printf("Shuffled array: ");
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");

    int max = findMax(array);

    printf("Maximum value in array: %d\n", max);

    free(array);

    return 0;
}