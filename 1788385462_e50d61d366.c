#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Pattern
typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.size = 0;
    return &instance;
}

void addData(int value) {
    Singleton* instance = getInstance();
    if (instance->size < ARRAY_SIZE) {
        instance->data[instance->size++] = value;
    } else {
        printf("Array is full\n");
    }
}

void printData() {
    Singleton* instance = getInstance();
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    for (int i = 0; i < 20; i++) {
        addData(rand() % 100);
    }
    printData();
    return 0;
}