#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategy1() {
    Singleton *singleton = getInstance();
    printf("Strategy 1: Singleton data = %d\n", singleton->data);
}

void strategy2() {
    Singleton *singleton = getInstance();
    printf("Strategy 2: Singleton data = %d\n", singleton->data);
}

Strategy strategies[2] = {strategy1, strategy2};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    strategies[choice]();
    return 0;
}