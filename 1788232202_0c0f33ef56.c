#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} RandomizedArray;

void shuffle(int arr[], int n) {
    srand(time(0));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

RandomizedArray* createRandomizedArray(int size) {
    RandomizedArray* array = (RandomizedArray*)malloc(sizeof(RandomizedArray));
    array->size = size;
    for (int i = 0; i < size; i++) {
        array->data[i] = i + 1;
    }
    shuffle(array->data, size);
    return array;
}

void printArray(RandomizedArray* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    int size = 10;
    RandomizedArray* array = createRandomizedArray(size);
    printArray(array);
    free(array);
    return 0;
}