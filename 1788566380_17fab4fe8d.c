#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCES 1

typedef struct {
    int id;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES] = {0};
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCES) {
        instances[instanceCount].id = rand();
        instanceCount++;
    }

    return instances;
}

// Strategy pattern
typedef struct {
    void (*execute)();
} Strategy;

typedef struct {
    Strategy strategy;
    int data;
} Context;

void strategyA(Context* context) {
    printf("Executing strategy A with data: %d\n", context->data);
}

void strategyB(Context* context) {
    printf("Executing strategy B with data: %d\n", context->data);
}

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = *strategy;
}

void executeStrategy(Context* context) {
    context->strategy.execute(context);
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton ID: %d\n", singleton->id);

    Strategy strategies[2] = {{strategyA}, {strategyB}};
    Context context = {{strategyA}, rand() % 100};

    printf("Initial strategy: ");
    executeStrategy(&context);

    int choice;
    printf("Choose a new strategy (1 for A, 2 for B): ");
    scanf("%d", &choice);

    if (choice == 1) {
        setStrategy(&context, &strategies[0]);
    } else if (choice == 2) {
        setStrategy(&context, &strategies[1]);
    }

    printf("New strategy: ");
    executeStrategy(&context);

    return 0;
}