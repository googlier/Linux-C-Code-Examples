#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        instance.instance = &instance;
        initialized = 1;
    }
    return instance.instance;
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

void setStrategy(Strategy *strategy, int operation) {
    if (operation == 1) {
        strategy->execute = add;
    } else {
        strategy->execute = subtract;
    }
}

// Factory Method Design Pattern
typedef struct Creator {
    Strategy *createStrategy();
} Creator;

Creator* createCreator(int operation) {
    static Creator creator;
    if (operation == 1) {
        creator.createStrategy = (Strategy*)getInstance;
    } else {
        creator.createStrategy = NULL;
    }
    return &creator;
}

int main() {
    srand(time(NULL));
    int a = rand() % 100;
    int b = rand() % 100;
    int operation = rand() % 2 + 1;

    Creator* creator = createCreator(operation);
    if (creator && creator->createStrategy) {
        Strategy* strategy = creator->createStrategy();
        int result = strategy->execute(a, b);
        printf("Operation: %d\n", operation);
        printf("Result: %d\n", result);
    } else {
        printf("Invalid operation\n");
    }

    return 0;
}