#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*operation)(int);
} Strategy;

void operationA(int value) {
    printf("Operation A: %d\n", value * 2);
}

void operationB(int value) {
    printf("Operation B: %d\n", value + 5);
}

Strategy strategies[] = { {operationA}, {operationB} };

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    int value = singleton->value;
    Strategy* strategy = strategies[rand() % 2];
    strategy->operation(value);
    return 0;
}