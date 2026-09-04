#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = 42;
    }
    return instance;
}

// Decorator Design Pattern
typedef void (*Operation)(void);

typedef struct Decorator {
    Operation operation;
    struct Decorator* next;
} Decorator;

void executeDecorators(Decorator* decorators) {
    Decorator* current = decorators;
    while (current != NULL) {
        current->operation();
        current = current->next;
    }
}

void printValue() {
    printf("Value: %d\n", *getInstance());
}

void multiplyByTwo() {
    int* value = getInstance();
    *value *= 2;
}

int main() {
    srand(time(0));

    Decorator* decorators = (Decorator*)malloc(sizeof(Decorator));
    decorators->operation = printValue;
    decorators->next = NULL;

    for (int i = 0; i < rand() % 5; i++) {
        Decorator* newDecorator = (Decorator*)malloc(sizeof(Decorator));
        if (rand() % 2 == 0) {
            newDecorator->operation = multiplyByTwo;
        } else {
            newDecorator->operation = printValue;
        }
        newDecorator->next = decorators;
        decorators = newDecorator;
    }

    executeDecorators(decorators);

    while (decorators != NULL) {
        Decorator* temp = decorators;
        decorators = decorators->next;
        free(temp);
    }

    free(instance);

    return 0;
}