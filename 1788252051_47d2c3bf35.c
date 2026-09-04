#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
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
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int multiply(int a, int b) {
    return a * b;
}

int divide(int a, int b) {
    if (b != 0) {
        return a / b;
    } else {
        return -1;
    }
}

void executeStrategy(Strategy* strategy, int a, int b) {
    if (strategy != NULL && strategy->execute != NULL) {
        printf("Result: %d\n", strategy->execute(a, b));
    } else {
        printf("Invalid strategy\n");
    }
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Strategy Pattern Usage
    Strategy addStrategy = {add};
    Strategy subStrategy = {subtract};
    Strategy mulStrategy = {multiply};
    Strategy divStrategy = {divide};

    executeStrategy(&addStrategy, 10, 5);
    executeStrategy(&subStrategy, 10, 5);
    executeStrategy(&mulStrategy, 10, 5);
    executeStrategy(&divStrategy, 10, 5);

    return 0;
}