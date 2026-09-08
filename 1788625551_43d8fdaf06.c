#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int value) {
    printf("Strategy 1: %d\n", value * 2);
}

void strategy2(int value) {
    printf("Strategy 2: %d\n", value * 3);
}

Strategy* createStrategy(int choice) {
    if (choice == 1) {
        return (Strategy*)strategy1;
    } else if (choice == 2) {
        return (Strategy*)strategy2;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2 + 1;
    int value = rand() % 100;
    Strategy* strategy = createStrategy(choice);
    Singleton* singleton = getInstance(value);
    printf("Singleton Value: %d\n", singleton->value);
    strategy(value);
    return 0;
}