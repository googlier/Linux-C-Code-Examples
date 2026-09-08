#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Pattern
typedef struct {
    int type;
    void (*operation)();
} Factory;

void operationA() {
    Singleton* instance = getInstance();
    printf("Operation A: Value = %d\n", instance->value);
}

void operationB() {
    Singleton* instance = getInstance();
    printf("Operation B: Value = %d\n", instance->value);
}

Factory* createFactory(int type) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->type = type;
    if (type == 0) {
        factory->operation = operationA;
    } else {
        factory->operation = operationB;
    }
    return factory;
}

int main() {
    srand(time(NULL));
    Factory* factory = createFactory(rand() % 2);
    factory->operation();
    free(factory);
    return 0;
}