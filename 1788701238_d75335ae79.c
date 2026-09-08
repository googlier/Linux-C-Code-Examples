#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
    int instances;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    if (instance.instances < MAX_INSTANCES) {
        instance.value = value;
        instance.instances++;
        return &instance;
    } else {
        printf("Singleton instance limit reached\n");
        return NULL;
    }
}

// Strategy design pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing strategy B with value: %d\n", value);
}

Strategy strategies[] = { {strategyA}, {strategyB} };

// Factory design pattern
typedef struct {
    Strategy* (*createStrategy)(int);
} Factory;

Factory factory = { .createStrategy = strategyA };

Strategy* createStrategy(int choice) {
    if (choice == 1) {
        return &strategies[0];
    } else if (choice == 2) {
        return &strategies[1];
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;

    Singleton* singletonInstance = getInstance(value);
    if (singletonInstance) {
        printf("Singleton value: %d\n", singletonInstance->value);
    }

    int strategyChoice = rand() % 2 + 1;
    Strategy* strategy = createStrategy(strategyChoice);
    if (strategy) {
        strategy->execute(value);
    } else {
        printf("Invalid strategy choice\n");
    }

    return 0;
}