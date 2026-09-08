#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int arraySize = rand() % 10 + 5;
    int array[arraySize];

    for(int i = 0; i < arraySize; i++) {
        array[i] = rand() % 100;
    }

    printf("Original Array: ");
    for(int i = 0; i < arraySize; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    for(int i = 0; i < arraySize - 1; i++) {
        for(int j = 0; j < arraySize - i - 1; j++) {
            if(array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }

    printf("Sorted Array: ");
    for(int i = 0; i < arraySize; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}