#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Pattern
typedef void (*Strategy)(int, int);

void add(int a, int b) {
    printf("Result: %d\n", a + b);
}

void subtract(int a, int b) {
    printf("Result: %d\n", a - b);
}

// Factory Pattern
typedef struct {
    Strategy strategy;
} OperationFactory;

OperationFactory* createOperation(char* operation) {
    OperationFactory* factory = (OperationFactory*)malloc(sizeof(OperationFactory));
    if (strcmp(operation, "add") == 0) {
        factory->strategy = add;
    } else if (strcmp(operation, "subtract") == 0) {
        factory->strategy = subtract;
    }
    return factory;
}

int main() {
    srand(time(NULL));
    int a = rand() % 100;
    int b = rand() % 100;
    char* operation = rand() % 2 ? "add" : "subtract";

    OperationFactory* factory = createOperation(operation);
    Singleton* instance = getInstance();
    instance->value = a * b;

    factory->strategy(instance->value, b);

    free(factory);
    return 0;
}