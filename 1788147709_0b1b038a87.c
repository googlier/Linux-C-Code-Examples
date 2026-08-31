#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int *uniqueInstance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->uniqueInstance = instance;
        srand(time(0));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*strategy)(int);
} Strategy;

void strategyA(int number) {
    printf("Strategy A: %d\n", number * number);
}

void strategyB(int number) {
    printf("Strategy B: %d\n", number * 2);
}

int main() {
    Strategy strategies[] = {strategyA, strategyB};
    int choice = rand() % 2;

    Singleton *singleton = getInstance();
    strategies[choice](singleton->data);

    return 0;
}