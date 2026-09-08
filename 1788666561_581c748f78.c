#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int data[ARRAY_SIZE];
    int count;
    int* (*getInstance)(void);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.count = ARRAY_SIZE;
        initialized = 1;
    }
    return &instance;
}

int* SingletonGetInstance() {
    return getInstance()->data;
}

int main() {
    int* numbers = SingletonGetInstance();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");
    return 0;
}