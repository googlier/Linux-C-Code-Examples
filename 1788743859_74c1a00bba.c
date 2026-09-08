#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int);

void StrategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void StrategyB(int data) {
    printf("Strategy B: %d\n", data);
}

void executeStrategy(Strategy strategy, int data) {
    strategy(data);
}

int main() {
    srand(time(0));
    struct Singleton* singleton = getInstance();
    int data = singleton->data;
    executeStrategy(StrategyA, data);
    executeStrategy(StrategyB, data);
    return 0;
}