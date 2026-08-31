#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int size;
} Array;

Array* createArray() {
    Array* array = (Array*)malloc(sizeof(Array));
    array->size = rand() % SIZE + 1;
    for(int i = 0; i < array->size; i++) {
        array->data[i] = rand() % 100;
    }
    return array;
}

void printArray(Array* array) {
    printf("[");
    for(int i = 0; i < array->size; i++) {
        printf("%d", array->data[i]);
        if(i < array->size - 1) printf(", ");
    }
    printf("]\n");
}

void shuffleArray(Array* array) {
    for(int i = array->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array->data[i];
        array->data[i] = array->data[j];
        array->data[j] = temp;
    }
}

int main() {
    srand(time(0));
    Array* array = createArray();
    printf("Original Array: ");
    printArray(array);
    shuffleArray(array);
    printf("Shuffled Array: ");
    printArray(array);
    free(array);
    return 0;
}