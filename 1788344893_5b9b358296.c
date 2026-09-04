#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.data = rand() % 100;
        firstTime = 0;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*createInstance)();
} Factory;

void* createSingletonFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createInstance = getInstance;
    return factory;
}

int main() {
    srand(time(NULL));
    
    Factory* factory = (Factory*)createSingletonFactory();
    Singleton* instance1 = factory->createInstance();
    Singleton* instance2 = factory->createInstance();
    
    printf("Data from instance1: %d\n", instance1->data);
    printf("Data from instance2: %d\n", instance2->data);
    
    printf("Are both instances the same? %s\n", (instance1 == instance2) ? "Yes" : "No");
    
    free(factory);
    return 0;
}