#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = instance;
        instance->value = rand() % MAX;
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

Strategy* createStrategy(char* operation) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (strcmp(operation, "add") == 0) {
        strategy->execute = add;
    } else if (strcmp(operation, "subtract") == 0) {
        strategy->execute = subtract;
    } else {
        strategy->execute = NULL;
    }
    return strategy;
}

int main() {
    srand(time(NULL));
    
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Strategy* strategy = createStrategy("add");
    int result = strategy->execute(10, 5);
    printf("Result: %d\n", result);

    free(strategy);
    return 0;
}