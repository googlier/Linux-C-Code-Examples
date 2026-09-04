#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*getValue)();
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->getValue = (int (*)())(&instance->data);
    }
    return instance;
}

// Factory Design Pattern
typedef enum {
    TYPE_A,
    TYPE_B,
    TYPE_C
} ObjectType;

typedef struct {
    void (*doSomething)();
} Object;

Object* createObject(ObjectType type) {
    switch (type) {
        case TYPE_A:
            Object* objA = (Object*)malloc(sizeof(Object));
            objA->doSomething = (void (*)())(&printA);
            return objA;
        case TYPE_B:
            Object* objB = (Object*)malloc(sizeof(Object));
            objB->doSomething = (void (*)())(&printB);
            return objB;
        case TYPE_C:
            Object* objC = (Object*)malloc(sizeof(Object));
            objC->doSomething = (void (*)())(&printC);
            return objC;
        default:
            return NULL;
    }
}

void printA() {
    printf("Object A\n");
}

void printB() {
    printf("Object B\n");
}

void printC() {
    printf("Object C\n");
}

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing strategy A\n");
}

void strategyB() {
    printf("Executing strategy B\n");
}

void executeStrategy(Strategy* strategy) {
    strategy->execute();
}

int main() {
    srand(time(NULL));

    // Singleton Pattern
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->getValue());

    // Factory Pattern
    ObjectType type = (ObjectType)(rand() % 3);
    Object* obj = createObject(type);
    if (obj != NULL) {
        obj->doSomething();
        free(obj);
    }

    // Strategy Pattern
    Strategy strategy = (type == TYPE_A) ? (Strategy){strategyA} : (Strategy){strategyB};
    executeStrategy(&strategy);

    return 0;
}