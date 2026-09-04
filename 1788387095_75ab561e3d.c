#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    int type;
    void (*create)();
} Factory;

void createA() {
    printf("Creating A\n");
}

void createB() {
    printf("Creating B\n");
}

Factory factoryArray[] = {{0, createA}, {1, createB}};

void* createObject(int type) {
    if (type < 0 || type >= 2) return NULL;
    factoryArray[type].create();
    return NULL;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy strategyArray[] = {strategyA, strategyB};

void executeStrategy(int index) {
    if (index < 0 || index >= 2) return;
    strategyArray[index].execute();
}

int main() {
    srand(time(0));
    
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);
    
    int factoryType = rand() % 2;
    createObject(factoryType);
    
    int strategyIndex = rand() % 2;
    executeStrategy(strategyIndex);
    
    return 0;
}