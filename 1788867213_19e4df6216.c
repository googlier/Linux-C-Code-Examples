#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

int generateRandomNumber() {
    return rand() % 100;
}

void fillArray(int array[], int size) {
    for(int i = 0; i < size; i++) {
        array[i] = generateRandomNumber();
    }
}

void printArray(int array[], int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int findMax(int array[], int size) {
    int max = array[0];
    for(int i = 1; i < size; i++) {
        if(array[i] > max) {
            max = array[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));
    int array[ARRAY_SIZE];
    fillArray(array, ARRAY_SIZE);
    printf("Array: ");
    printArray(array, ARRAY_SIZE);
    int max = findMax(array, ARRAY_SIZE);
    printf("Max number: %d\n", max);
    return 0;
}