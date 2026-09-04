#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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

// Factory Design Pattern
typedef struct {
    void (*create)();
} Factory;

Factory* createFactory(int type) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    switch (type) {
        case 0:
            factory->create = getInstance;
            break;
        default:
            printf("Unknown type\n");
            free(factory);
            return NULL;
    }
    return factory;
}

int main() {
    srand(time(NULL));
    Factory* factory = createFactory(rand() % 2);
    if (factory) {
        Singleton* singleton = factory->create();
        printf("Singleton data: %d\n", singleton->data);
        free(factory);
    }
    return 0;
}