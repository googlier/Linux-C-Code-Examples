#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Singleton;

Singleton* getSingletonInstance() {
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

int main() {
    Singleton* instance = getSingletonInstance();
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
    return 0;
}