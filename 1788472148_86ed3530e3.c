#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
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

// Factory Design Pattern
typedef struct Factory {
    Singleton* (*createInstance)();
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createInstance = getInstance;
    return factory;
}

int main() {
    srand(time(0));
    Factory* factory = createFactory();
    Singleton* instance1 = factory->createInstance();
    Singleton* instance2 = factory->createInstance();
    
    printf("Instance 1 Value: %d\n", instance1->value);
    printf("Instance 2 Value: %d\n", instance2->value);
    
    if (instance1 == instance2) {
        printf("Singleton Pattern is working correctly.\n");
    } else {
        printf("Singleton Pattern is not working correctly.\n");
    }
    
    free(factory);
    free(instance1);
    free(instance2);
    
    return 0;
}