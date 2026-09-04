#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*operation)(int);
} Strategy;

void operationA(int x) {
    printf("Operation A: %d\n", x);
}

void operationB(int x) {
    printf("Operation B: %d\n", x);
}

void operationC(int x) {
    printf("Operation C: %d\n", x);
}

void executeStrategy(Strategy* strategy, int x) {
    strategy->operation(x);
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Strategy Pattern Usage
    Strategy strategies[3] = { {operationA}, {operationB}, {operationC} };
    int index = rand() % 3;
    executeStrategy(&strategies[index], singleton->value);

    return 0;
}