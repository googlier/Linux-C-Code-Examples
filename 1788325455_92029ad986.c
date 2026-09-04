#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

void shuffle(Array *array) {
    srand(time(NULL));
    for (int i = SIZE - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        int temp = array->data[i];
        array->data[i] = array->data[j];
        array->data[j] = temp;
    }
}

void printArray(Array *array) {
    for (int i = 0; i < SIZE; ++i) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    Array array = { {1, 2, 3, 4, 5, 6, 7, 8, 9, 10} };
    shuffle(&array);
    printArray(&array);
    return 0;
}