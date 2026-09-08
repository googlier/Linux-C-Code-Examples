#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int *data;
    int count;
} Singleton;

Singleton *getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = (int *)malloc(SIZE * sizeof(int));
        instance->count = 0;
    }
    return instance;
}

void addData(int value) {
    Singleton *instance = getInstance();
    if (instance->count < SIZE) {
        instance->data[instance->count++] = value;
    }
}

void printData() {
    Singleton *instance = getInstance();
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 15; i++) {
        addData(rand() % 100);
    }
    printData();
    return 0;
}