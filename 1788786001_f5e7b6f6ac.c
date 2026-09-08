#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.count = 0;
    return &instance;
}

void addData(int value) {
    Singleton *instance = getInstance();
    if (instance->count < MAX_SIZE) {
        instance->data[instance->count++] = value;
    } else {
        printf("Array is full!\n");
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
    srand(time(0));
    for (int i = 0; i < 15; i++) {
        addData(rand() % 100);
    }
    printData();
    return 0;
}