#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory pattern
typedef struct {
    int (*create)();
} Factory;

Factory* createFactory() {
    static Factory factory;
    factory.create = getInstance;
    return &factory;
}

int main() {
    srand(time(NULL));
    Factory* factory = createFactory();
    Singleton* singleton = factory->create();
    printf("Random number: %d\n", singleton->data);
    return 0;
}