#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10
typedef struct {
    int value;
} Object;

Object* objectPool[MAX_OBJECTS];
int objectIndex = 0;

Object* getObject() {
    if (objectIndex >= MAX_OBJECTS) {
        printf("Object pool is full!\n");
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->value = rand() % 100;
    objectPool[objectIndex++] = obj;
    return obj;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A: %d\n", num);
}

void strategyB(int num) {
    printf("Strategy B: %d\n", num * 2);
}

Strategy strategies[] = { {strategyA}, {strategyB} };

void executeStrategy(Strategy strategy, int num) {
    strategy.execute(num);
}

int main() {
    srand(time(NULL));

    // Create an object using Singleton
    Object* obj = getObject();
    if (obj) {
        printf("Object created with value: %d\n", obj->value);
    }

    // Execute a strategy using Strategy
    executeStrategy(strategies[rand() % 2], obj->value);

    return 0;
}