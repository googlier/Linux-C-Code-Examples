#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static struct Singleton* instance = NULL;
struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    free(instance);
    instance = NULL;
}

// Strategy design pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: Data multiplied by 2 = %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: Data divided by 2 = %d\n", data / 2);
}

// Context class using Strategy pattern
typedef struct Context {
    Strategy* strategy;
    int data;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy->execute(context->data);
}

int main() {
    srand(time(NULL));

    Context* context = (Context*)malloc(sizeof(Context));
    context->data = getInstance()->data;

    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    int choice = rand() % 2;
    if (choice == 0) {
        strategy->execute = strategyA;
    } else {
        strategy->execute = strategyB;
    }

    setStrategy(context, strategy);
    executeStrategy(context);

    freeInstance();
    free(context);
    free(strategy);

    return 0;
}