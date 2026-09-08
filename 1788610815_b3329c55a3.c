#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Factory Design Pattern
typedef struct {
    void (*createArray)(int arr[], int size);
    void (*printArray)(int arr[], int size);
} ArrayProcessor;

void createRandomArray(int arr[], int size) {
    srand(time(0));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

ArrayProcessor* createArrayProcessor() {
    ArrayProcessor* processor = (ArrayProcessor*)malloc(sizeof(ArrayProcessor));
    processor->createArray = createRandomArray;
    processor->printArray = printArray;
    return processor;
}

int main() {
    ArrayProcessor* processor = createArrayProcessor();
    int arr[ARRAY_SIZE];
    processor->createArray(arr, ARRAY_SIZE);
    processor->printArray(arr, ARRAY_SIZE);
    free(processor);
    return 0;
}