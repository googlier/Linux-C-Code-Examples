#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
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

// Strategy Pattern
typedef struct {
    int (*operation)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy* getStrategy(char* operation) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (strcmp(operation, "add") == 0) {
        strategy->operation = add;
    } else if (strcmp(operation, "subtract") == 0) {
        strategy->operation = subtract;
    }
    return strategy;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Strategy* strategy = getStrategy("add");
    int result = strategy->operation(10, 5);
    printf("Addition result: %d\n", result);

    free(singleton);
    free(strategy);

    return 0;
}