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
        if (instance == NULL) {
            exit(1);
        }
        instance->instance = instance;
        srand(time(NULL));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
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

int main() {
    Strategy strategy;
    setStrategy(&strategy, add);

    Singleton* singleton = getInstance();
    int result = strategy.execute(singleton->data, 10);

    printf("Result: %d\n", result);

    free(singleton);
    return 0;
}