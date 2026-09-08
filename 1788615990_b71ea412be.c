#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
} Singleton;

Singleton *getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.data = (int *)malloc(SIZE * sizeof(int));
        instance.size = SIZE;
        for (int i = 0; i < SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        initialized = 1;
    }

    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*createInstance)();
} Factory;

void createInstance() {
    Singleton *singleton = getInstance();
    for (int i = 0; i < singleton->size; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Factory factory;
    factory.createInstance = createInstance;

    factory.createInstance();

    return 0;
}