#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Design Pattern: Singleton
// Ensure a class has only one instance and provide a global point of access to it

typedef struct {
    int data[ARRAY_SIZE];
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        initialized = 1;
    }
    return &instance;
}

void printData() {
    Singleton* instance = getInstance();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    printData();
    return 0;
}