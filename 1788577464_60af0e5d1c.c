#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int value;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

void destroyInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Strategy design pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy* getStrategy(int operation) {
    if (operation == 1) {
        return (Strategy*)malloc(sizeof(Strategy));
        (*strategy).execute = add;
    } else if (operation == 2) {
        Strategy *strategy = (Strategy*)malloc(sizeof(Strategy));
        (*strategy).execute = subtract;
        return strategy;
    } else {
        return NULL;
    }
}

void freeStrategy(Strategy *strategy) {
    free(strategy);
}

int main() {
    srand(time(NULL));
    struct Singleton *singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    destroyInstance();

    Strategy *strategy = getStrategy(rand() % 2 + 1);
    if (strategy != NULL) {
        int a = rand() % 100;
        int b = rand() % 100;
        printf("Result of strategy: %d\n", strategy->execute(a, b));
        freeStrategy(strategy);
    }

    return 0;
}