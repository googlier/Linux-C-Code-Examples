#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void executeAdd(int x) {
    printf("Adding %d\n", x);
}

void executeSubtract(int x) {
    printf("Subtracting %d\n", x);
}

void executeMultiply(int x) {
    printf("Multiplying by %d\n", x);
}

void executeDivide(int x) {
    if (x != 0) {
        printf("Dividing by %d\n", x);
    } else {
        printf("Division by zero\n");
    }
}

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(char*);
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createStrategy = createStrategy;
    return factory;
}

Strategy* createStrategy(char* type) {
    if (strcmp(type, "add") == 0) {
        return (Strategy*)malloc(sizeof(Strategy));
    } else if (strcmp(type, "subtract") == 0) {
        return (Strategy*)malloc(sizeof(Strategy));
    } else if (strcmp(type, "multiply") == 0) {
        return (Strategy*)malloc(sizeof(Strategy));
    } else if (strcmp(type, "divide") == 0) {
        return (Strategy*)malloc(sizeof(Strategy));
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Factory* factory = createFactory();

    char* type = "add";
    Strategy* strategy = factory->createStrategy(type);
    strategy->execute(5);

    type = "multiply";
    strategy = factory->createStrategy(type);
    strategy->execute(3);

    free(factory);
    free(singleton);

    return 0;
}