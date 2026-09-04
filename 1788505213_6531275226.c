#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->data = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int data) {
    printf("Strategy 1: Data multiplied by 2: %d\n", data * 2);
}

void strategy2(int data) {
    printf("Strategy 2: Data incremented by 10: %d\n", data + 10);
}

// Context
typedef struct Context {
    Strategy* strategy;
    int data;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute(context->data);
    }
}

int main() {
    srand(time(NULL));

    struct Singleton* singletonInstance = getInstance();
    if (singletonInstance != NULL) {
        printf("Singleton Data: %d\n", singletonInstance->data);
    }

    struct Strategy strategyArray[2] = { { strategy1 }, { strategy2 } };
    struct Context context;

    context.data = singletonInstance->data;

    int choice = rand() % 2;
    setStrategy(&context, &strategyArray[choice]);
    executeStrategy(&context);

    freeInstance();

    return 0;
}