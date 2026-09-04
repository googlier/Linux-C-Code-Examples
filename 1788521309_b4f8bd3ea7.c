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

// Factory Method Design Pattern
typedef struct {
    void (*operation)(void);
} Factory;

void operationA(void) {
    printf("Operation A\n");
}

void operationB(void) {
    printf("Operation B\n");
}

Factory* createFactory(int type) {
    Factory* factory;
    if (type == 1) {
        factory = (Factory*)malloc(sizeof(Factory));
        factory->operation = operationA;
    } else {
        factory = (Factory*)malloc(sizeof(Factory));
        factory->operation = operationB;
    }
    return factory;
}

int main() {
    srand(time(NULL));

    // Singleton
    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    // Factory Method
    int factoryType = rand() % 2;
    Factory* factory = createFactory(factoryType);
    factory->operation();

    free(factory);

    return 0;
}