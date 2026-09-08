#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % MAX;
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy Strategy;
typedef int (*Operation)(int, int);

struct Strategy {
    Operation operation;
};

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy* getStrategy(char* operation) {
    Strategy* strategy = malloc(sizeof(Strategy));
    if (strcmp(operation, "add") == 0) {
        strategy->operation = add;
    } else if (strcmp(operation, "subtract") == 0) {
        strategy->operation = subtract;
    } else {
        strategy->operation = NULL;
    }
    return strategy;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    int value = singleton->value;

    Strategy* strategy = getStrategy("add");
    if (strategy->operation != NULL) {
        int result = strategy->operation(value, value);
        printf("Result: %d\n", result);
    } else {
        printf("Invalid operation\n");
    }

    free(strategy);

    return 0;
}