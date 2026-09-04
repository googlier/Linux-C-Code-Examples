#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_ITERATIONS 100

typedef struct {
    int* data;
    int size;
} DataHolder;

DataHolder* getInstance() {
    static DataHolder* instance = NULL;
    if (instance == NULL) {
        instance = (DataHolder*)malloc(sizeof(DataHolder));
        instance->data = (int*)malloc(MAX_ITERATIONS * sizeof(int));
        instance->size = 0;
    }
    return instance;
}

void addData(int value) {
    DataHolder* instance = getInstance();
    if (instance->size < MAX_ITERATIONS) {
        instance->data[instance->size++] = value;
    }
}

void printData() {
    DataHolder* instance = getInstance();
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

// Problem: Generate a list of random integers and print them using Singleton Design Pattern

int main() {
    srand(time(NULL));
    for (int i = 0; i < MAX_ITERATIONS; i++) {
        int randomValue = rand() % 100;
        addData(randomValue);
    }
    printData();
    return 0;
}