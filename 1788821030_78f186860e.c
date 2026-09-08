#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
    struct Singleton *instance;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy design pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA() {
    printf("Executing strategy A\n");
}

void strategyB() {
    printf("Executing strategy B\n");
}

void strategyC() {
    printf("Executing strategy C\n");
}

// Context class
struct Context {
    Strategy *strategy;
    void executeStrategy() {
        if (strategy != NULL) {
            strategy->execute();
        }
    }
    void setStrategy(Strategy *s) {
        strategy = s;
    }
};

int main() {
    srand(time(NULL));

    // Singleton pattern usage
    struct Singleton *singletonInstance = getInstance();
    printf("Singleton data: %d\n", singletonInstance->data);

    // Strategy pattern usage
    struct Context context;
    Strategy *strategy = (Strategy*)malloc(sizeof(Strategy));
    int choice = rand() % 3;
    if (choice == 0) {
        strategy->execute = strategyA;
    } else if (choice == 1) {
        strategy->execute = strategyB;
    } else {
        strategy->execute = strategyC;
    }
    context.setStrategy(strategy);
    context.executeStrategy();

    free(strategy);

    return 0;
}