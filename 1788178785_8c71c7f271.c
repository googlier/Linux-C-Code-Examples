#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton* instance = NULL;

Singleton* getSingleton() {
    static int count = 0;
    if (instance == NULL && count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        count++;
    }
    return instance;
}

void destroySingleton() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Strategy Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = {strategyA, strategyB};

// Context using Strategy Pattern
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, int choice) {
    if (choice == 0) {
        context->strategy = &strategies[0];
    } else {
        context->strategy = &strategies[1];
    }
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute();
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getSingleton();
    printf("Singleton Data: %d\n", singleton->data);
    destroySingleton();

    Context context;
    setStrategy(&context, rand() % 2);
    executeStrategy(&context);

    return 0;
}