#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int* shuffleArray(int* array, int size) {
    srand(time(0));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
    return array;
}

void printArray(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    int array[SIZE] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int* shuffledArray = shuffleArray(array, SIZE);
    printArray(shuffledArray, SIZE);
    return 0;
}