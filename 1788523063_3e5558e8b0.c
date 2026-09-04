#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_SIZE 100

typedef struct {
    int array[MAX_SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void addElement(Singleton* instance, int value) {
    if (instance->count < MAX_SIZE) {
        instance->array[instance->count++] = value;
    } else {
        printf("Array is full\n");
    }
}

void printArray(Singleton* instance) {
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    for (int i = 0; i < 15; i++) {
        addElement(singleton, rand() % 100);
    }
    printArray(singleton);
    return 0;
}