#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int length;
} Array;

void initializeArray(Array *arr) {
    srand(time(0));
    for(int i = 0; i < SIZE; i++) {
        arr->data[i] = rand() % 100;
        arr->length++;
    }
}

void printArray(Array *arr) {
    for(int i = 0; i < arr->length; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int linearSearch(Array *arr, int target) {
    for(int i = 0; i < arr->length; i++) {
        if(arr->data[i] == target) {
            return i;
        }
    }
    return -1;
}

int main() {
    Array myArray;
    initializeArray(&myArray);
    printArray(&myArray);

    int target = myArray.data[rand() % myArray.length];
    int index = linearSearch(&myArray, target);

    if(index != -1) {
        printf("Element found at index: %d\n", index);
    } else {
        printf("Element not found\n");
    }

    return 0;
}