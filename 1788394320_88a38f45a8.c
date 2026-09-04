#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Design Pattern: Singleton
// Implementation: Lazy Initialization
typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instance;
    if (instance.count == 0) {
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.count = 1;
    }
    return &instance;
}

void printArray(Singleton* instance) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Singleton* instance = getSingletonInstance();
    printArray(instance);
    return 0;
}