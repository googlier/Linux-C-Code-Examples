#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = rand();
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A executed with data: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B executed with data: %d\n", data);
}

void executeStrategy(Strategy *strategy, int data) {
    strategy->execute(data);
}

int main() {
    srand(time(NULL));

    // Singleton Usage
    Singleton *singleton1 = getInstance();
    Singleton *singleton2 = getInstance();

    if (singleton1 == singleton2) {
        printf("Singleton instance is same\n");
    } else {
        printf("Singleton instance is different\n");
    }

    // Strategy Pattern Usage
    Strategy strategy = {strategyA};
    executeStrategy(&strategy, 42);

    strategy.execute = strategyB;
    executeStrategy(&strategy, 24);

    return 0;
}