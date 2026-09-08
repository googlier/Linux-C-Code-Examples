#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int id;
} Singleton;

Singleton* getInstance(int id) {
    static Singleton* instances[MAX_INSTANCES] = {NULL};
    static int count = 0;
    if (count < MAX_INSTANCES && instances[count] == NULL) {
        instances[count++] = (Singleton*)malloc(sizeof(Singleton));
        instances[count-1]->id = id;
    }
    return instances[0];
}

// Factory Design Pattern
typedef struct {
    int type;
    void (*operation)();
} Factory;

void operationA() {
    printf("Operation A\n");
}

void operationB() {
    printf("Operation B\n");
}

Factory* createFactory(int type) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->type = type;
    if (type == 1) {
        factory->operation = operationA;
    } else if (type == 2) {
        factory->operation = operationB;
    }
    return factory;
}

int main() {
    // Singleton Usage
    Singleton* singletonA = getInstance(1);
    Singleton* singletonB = getInstance(2);
    printf("Singleton A ID: %d\n", singletonA->id);
    printf("Singleton B ID: %d\n", singletonB->id);
    printf("Singleton A is %s\n", singletonA == singletonB ? "same" : "different");

    // Factory Usage
    Factory* factoryA = createFactory(1);
    Factory* factoryB = createFactory(2);
    factoryA->operation();
    factoryB->operation();
    free(factoryA);
    free(factoryB);

    return 0;
}