#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
    struct Singleton *next;
};

struct Singleton* getSingletonInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
        instance->next = NULL;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing Strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing Strategy B with data: %d\n", data);
}

// Context Pattern
struct Context {
    Strategy *strategy;
};

void setStrategy(struct Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(struct Context *context, int data) {
    context->strategy->execute(data);
}

int main() {
    srand(time(NULL));

    struct Context context;
    Strategy *strategy;

    int choice = rand() % 2;

    if (choice == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyA;
    } else {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyB;
    }

    setStrategy(&context, strategy);
    executeStrategy(&context, rand() % 100);

    if (choice == 0) {
        free(strategy);
    }

    return 0;
}