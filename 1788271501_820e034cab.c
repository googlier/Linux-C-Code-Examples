#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Pattern
typedef struct {
    void (*createInstance)();
} Factory;

void createInstance1() {
    getInstance()->value = 1;
}

void createInstance2() {
    getInstance()->value = 2;
}

Factory factory = {
    .createInstance = NULL
};

// Strategy Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategy1() {
    printf("Executing Strategy 1\n");
}

void strategy2() {
    printf("Executing Strategy 2\n");
}

Strategy strategies[] = {
    { .execute = strategy1 },
    { .execute = strategy2 }
};

int main() {
    srand(time(NULL));
    int choice = rand() % 3;

    if (choice == 0) {
        factory.createInstance = createInstance1;
    } else if (choice == 1) {
        factory.createInstance = createInstance2;
    }

    if (factory.createInstance != NULL) {
        factory.createInstance();
        printf("Singleton Value: %d\n", getInstance()->value);
    }

    if (choice >= 0 && choice < 2) {
        strategies[choice].execute();
    }

    return 0;
}