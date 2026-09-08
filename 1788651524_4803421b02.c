#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*operation)();
} Factory;

void operationA() {
    Singleton* instance = getInstance();
    printf("Operation A: %d\n", instance->data);
}

void operationB() {
    Singleton* instance = getInstance();
    printf("Operation B: %d\n", instance->data);
}

Factory* createFactory(char* type) {
    if (strcmp(type, "A") == 0) {
        Factory* factory = (Factory*)malloc(sizeof(Factory));
        factory->operation = operationA;
        return factory;
    } else if (strcmp(type, "B") == 0) {
        Factory* factory = (Factory*)malloc(sizeof(Factory));
        factory->operation = operationB;
        return factory;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    Factory* factoryA = createFactory("A");
    Factory* factoryB = createFactory("B");
    factoryA->operation();
    factoryB->operation();
    free(factoryA);
    free(factoryB);
    return 0;
}