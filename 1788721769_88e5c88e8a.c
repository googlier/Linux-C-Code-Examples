#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int, int);
} Strategy;

void add(int a, int b) {
    printf("Result: %d\n", a + b);
}

void subtract(int a, int b) {
    printf("Result: %d\n", a - b);
}

Strategy addStrategy = {add};
Strategy subStrategy = {subtract};

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Factory strategyFactory = {getInstance};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Strategy* strategy = NULL;
    if (choice == 0) {
        strategy = strategyFactory.createStrategy(1);
        strategy->execute(10, 5);
    } else {
        strategy = strategyFactory.createStrategy(2);
        strategy->execute(10, 5);
    }

    return 0;
}