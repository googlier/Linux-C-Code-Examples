#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Array;

void initializeArray(Array *array) {
    array->count = 0;
}

void addElement(Array *array, int element) {
    if (array->count < ARRAY_SIZE) {
        array->data[array->count++] = element;
    }
}

int removeElement(Array *array, int element) {
    int found = 0;
    for (int i = 0; i < array->count; i++) {
        if (array->data[i] == element) {
            for (int j = i; j < array->count - 1; j++) {
                array->data[j] = array->data[j + 1];
            }
            array->count--;
            found = 1;
            break;
        }
    }
    return found;
}

int containsElement(const Array *array, int element) {
    for (int i = 0; i < array->count; i++) {
        if (array->data[i] == element) {
            return 1;
        }
    }
    return 0;
}

void printArray(const Array *array) {
    for (int i = 0; i < array->count; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Array myArray;
    initializeArray(&myArray);

    for (int i = 0; i < 5; i++) {
        addElement(&myArray, rand() % 100);
    }

    printf("Original Array: ");
    printArray(&myArray);

    int elementToRemove = myArray.data[rand() % myArray.count];
    if (removeElement(&myArray, elementToRemove)) {
        printf("Element %d removed\n", elementToRemove);
    } else {
        printf("Element %d not found\n", elementToRemove);
    }

    printf("Array after removal: ");
    printArray(&myArray);

    int elementToCheck = rand() % 100;
    if (containsElement(&myArray, elementToCheck)) {
        printf("Element %d found\n", elementToCheck);
    } else {
        printf("Element %d not found\n", elementToCheck);
    }

    return 0;
}