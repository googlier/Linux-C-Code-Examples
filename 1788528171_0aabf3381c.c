#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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
    }
    return instance;
}

// Strategy Design Pattern
typedef void (*Strategy)();

void strategyA() {
    printf("Strategy A executed\n");
}

void strategyB() {
    printf("Strategy B executed\n");
}

void executeStrategy(Strategy strategy) {
    strategy();
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Strategy strategies[] = {strategyA, strategyB};
    int choice = rand() % 2;
    executeStrategy(strategies[choice]);

    return 0;
}