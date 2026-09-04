#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*create)();
} Factory;

Factory* createFactory(int (*creator)()) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->create = creator;
    return factory;
}

int createRandomNumber() {
    return rand() % MAX_NUM;
}

int main() {
    srand(time(0));
    
    Factory* factory = createFactory(createRandomNumber);
    Singleton* singleton = getInstance();
    
    singleton->data = factory->create();
    
    printf("Random number: %d\n", singleton->data);
    
    free(factory);
    
    return 0;
}