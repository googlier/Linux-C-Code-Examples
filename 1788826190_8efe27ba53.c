#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* instance[MAX_INSTANCES] = {NULL};

Singleton* getInstance(int data) {
    if (instance[0] == NULL) {
        instance[0] = (Singleton*)malloc(sizeof(Singleton));
        if (instance[0] == NULL) {
            return NULL;
        }
        instance[0]->data = data;
    }
    return instance[0];
}

void destroyInstance() {
    if (instance[0] != NULL) {
        free(instance[0]);
        instance[0] = NULL;
    }
}

// Strategy Pattern
typedef struct {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy strategies[] = {{add}, {subtract}};

// Factory Method Pattern
typedef struct {
    Strategy* (*createStrategy)(int);
} StrategyFactory;

Strategy* createAddStrategy(int data) {
    return &strategies[0];
}

Strategy* createSubtractStrategy(int data) {
    return &strategies[1];
}

StrategyFactory factory = {createAddStrategy, createSubtractStrategy};

int main() {
    srand(time(NULL));

    int choice = rand() % 2;
    Strategy* strategy = NULL;

    if (choice == 0) {
        strategy = factory.createStrategy(choice);
        printf("Adding 5 and 3: %d\n", strategy->execute(5, 3));
    } else {
        strategy = factory.createStrategy(choice);
        printf("Subtracting 5 and 3: %d\n", strategy->execute(5, 3));
    }

    Singleton* singleton = getInstance(42);
    printf("Singleton data: %d\n", singleton->data);

    destroyInstance();

    return 0;
}