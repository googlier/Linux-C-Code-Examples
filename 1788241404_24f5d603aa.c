#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Pattern
typedef struct {
    int data;
    int index;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    if (instance.data == 0) {
        instance.data = value;
        instance.index = rand() % ARRAY_SIZE;
    }
    return &instance;
}

void printSingletonData() {
    Singleton* instance = getInstance(0);
    printf("Singleton data: %d\n", instance->data);
    printf("Singleton index: %d\n", instance->index);
}

int main() {
    srand(time(NULL));

    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    printf("Original array: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    int sum = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        sum += array[i];
    }

    printf("Sum of array elements: %d\n", sum);

    printSingletonData();

    return 0;
}