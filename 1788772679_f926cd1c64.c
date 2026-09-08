#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instance_count = 0;
    if (instance_count < MAX_INSTANCES && instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->value = rand() % 100;
        instance_count++;
    }
    return instance;
}

// Strategy Pattern
typedef struct {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

void setStrategy(Strategy* strategy, int (*operation)(int, int)) {
    strategy->execute = operation;
}

// Factory Pattern
typedef struct {
    Strategy* strategy;
} OperationFactory;

OperationFactory* createOperationFactory(int operation_type) {
    OperationFactory* factory = (OperationFactory*)malloc(sizeof(OperationFactory));
    if (factory == NULL) {
        return NULL;
    }
    factory->strategy = (Strategy*)malloc(sizeof(Strategy));
    if (factory->strategy == NULL) {
        free(factory);
        return NULL;
    }
    if (operation_type == 1) {
        setStrategy(factory->strategy, add);
    } else if (operation_type == 2) {
        setStrategy(factory->strategy, subtract);
    } else {
        free(factory->strategy);
        free(factory);
        return NULL;
    }
    return factory;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    if (singleton != NULL) {
        printf("Singleton value: %d\n", singleton->value);
    }

    OperationFactory* factory = createOperationFactory(rand() % 2 + 1);
    if (factory != NULL) {
        int result = factory->strategy->execute(10, 5);
        printf("Operation result: %d\n", result);
        free(factory->strategy);
        free(factory);
    }

    return 0;
}