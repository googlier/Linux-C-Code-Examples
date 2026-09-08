#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data[SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        srand(time(NULL));
        for (int i = 0; i < SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.count = 0;
        initialized = 1;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*createInstance)();
} Factory;

Factory factory = {
    .createInstance = getInstance
};

int main() {
    Singleton* instance = factory.createInstance();
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
    return 0;
}