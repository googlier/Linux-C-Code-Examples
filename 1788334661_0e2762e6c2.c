#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = 0;
    }
    return instance;
}

// Factory Method Design Pattern
typedef int (*FactoryMethod)();

int createObject() {
    return rand() % 100;
}

FactoryMethod factory = createObject;

// Command Design Pattern
typedef void (*Command)();

void executeCommand() {
    factory();
}

int main() {
    srand(time(0));

    // Use Singleton Pattern
    int* singletonInstance = getInstance();
    *singletonInstance += 10;
    printf("Singleton Value: %d\n", *singletonInstance);

    // Use Factory Method Pattern
    factory = createObject;
    int randomObject = factory();
    printf("Random Object: %d\n", randomObject);

    // Use Command Design Pattern
    Command cmd = executeCommand;
    cmd();

    return 0;
}