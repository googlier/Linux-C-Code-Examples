#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Array;

void initArray(Array *array) {
    array->count = 0;
}

void addElement(Array *array, int value) {
    if (array->count < ARRAY_SIZE) {
        array->data[array->count++] = value;
    }
}

int findElement(Array *array, int value) {
    for (int i = 0; i < array->count; i++) {
        if (array->data[i] == value) {
            return i;
        }
    }
    return -1;
}

void shuffleArray(Array *array) {
    srand(time(NULL));
    for (int i = array->count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array->data[i];
        array->data[i] = array->data[j];
        array->data[j] = temp;
    }
}

void printArray(Array *array) {
    for (int i = 0; i < array->count; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    Array myArray;
    initArray(&myArray);

    for (int i = 0; i < 15; i++) {
        addElement(&myArray, rand() % 100);
    }

    printf("Original Array: ");
    printArray(&myArray);

    shuffleArray(&myArray);

    printf("Shuffled Array: ");
    printArray(&myArray);

    int searchValue = myArray.data[rand() % myArray.count];
    int index = findElement(&myArray, searchValue);

    if (index != -1) {
        printf("Element %d found at index %d\n", searchValue, index);
    } else {
        printf("Element %d not found\n", searchValue);
    }

    return 0;
}