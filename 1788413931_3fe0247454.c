#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.count = 0;
        srand(time(NULL));
        initialized = 1;
    }
    return &instance;
}

void addNumber(int number) {
    Singleton* instance = getInstance();
    if (instance->count < MAX_SIZE) {
        instance->data[instance->count++] = number;
    }
}

void printNumbers() {
    Singleton* instance = getInstance();
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    addNumber(rand() % 100);
    addNumber(rand() % 100);
    printNumbers();
    return 0;
}