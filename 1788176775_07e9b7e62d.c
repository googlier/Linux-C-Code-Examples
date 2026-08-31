#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (initialized < MAX_INSTANCE) {
        instance.count = 0;
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        initialized++;
    }

    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*createInstance)();
} Factory;

Factory* createFactory() {
    static Factory factory;
    factory.createInstance = getInstance;
    return &factory;
}

int main() {
    srand(time(0));

    Factory* factory = createFactory();
    Singleton* singleton = factory->createInstance();

    printf("Random Array:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");

    return 0;
}