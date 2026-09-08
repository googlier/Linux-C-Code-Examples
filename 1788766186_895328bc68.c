#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategy1(int data) {
    printf("Strategy 1: %d\n", data);
}

void strategy2(int data) {
    printf("Strategy 2: %d\n", data * data);
}

void executeStrategy(Strategy* strategy, int data) {
    if (strategy) {
        strategy->execute(data);
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy strategies[] = { {strategy1}, {strategy2} };
    int randomIndex = rand() % 2;
    executeStrategy(&strategies[randomIndex], singleton->data);

    return 0;
}