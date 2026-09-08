#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void setData(Singleton* instance, int value) {
    instance->data = value;
}

int getData(Singleton* instance) {
    return instance->data;
}

// Factory Design Pattern
typedef struct {
    void (*create)();
} Factory;

void createObject1() {
    printf("Object 1 created\n");
}

void createObject2() {
    printf("Object 2 created\n");
}

Factory factories[] = { {createObject1}, {createObject2} };

// Strategy Design Pattern
typedef struct {
    void (*algorithm)();
} Strategy;

void strategyA() {
    printf("Executing strategy A\n");
}

void strategyB() {
    printf("Executing strategy B\n");
}

Strategy strategies[] = { {strategyA}, {strategyB} };

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* instance = getInstance();
    setData(instance, 42);
    printf("Singleton Data: %d\n", getData(instance));

    // Factory Pattern Usage
    int factoryIndex = rand() % 2;
    factories[factoryIndex].create();

    // Strategy Pattern Usage
    int strategyIndex = rand() % 2;
    strategies[strategyIndex].algorithm();

    return 0;
}