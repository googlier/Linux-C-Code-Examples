#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int x) {
    printf("Strategy 1: %d\n", x);
}

void strategy2(int x) {
    printf("Strategy 2: %d\n", x * 2);
}

Strategy strategies[] = { {strategy1}, {strategy2} };

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Strategy Pattern Usage
    int choice = rand() % 2;
    strategies[choice].execute(singleton->value);

    return 0;
}