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

void addElement(int value) {
    Singleton* instance = getInstance();
    if (instance->count < ARRAY_SIZE) {
        instance->data[instance->count++] = value;
    } else {
        printf("Array is full\n");
    }
}

void printArray() {
    Singleton* instance = getInstance();
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));

    for (int i = 0; i < 15; i++) {
        addElement(rand() % 100);
    }

    printArray();

    return 0;
}