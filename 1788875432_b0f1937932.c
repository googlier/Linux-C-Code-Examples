#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.count = 0;
    return &instance;
}

void populateArray(int array[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
}

void printArray(int array[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    Singleton *singleton = getInstance();
    populateArray(singleton->data, ARRAY_SIZE);
    printArray(singleton->data, ARRAY_SIZE);
    return 0;
}