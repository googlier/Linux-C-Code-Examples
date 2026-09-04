#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % MAX;
        initialized = 1;
    }
    return &instance;
}

// Factory Pattern
typedef struct {
    int (*create)();
} Factory;

int createRandom() {
    return rand() % MAX;
}

Factory randomFactory = {createRandom};

// Strategy Pattern
typedef struct {
    int (*execute)(int);
} Strategy;

int addOne(int a) {
    return a + 1;
}

int multiplyByTwo(int a) {
    return a * 2;
}

Strategy strategies[] = {addOne, multiplyByTwo};
int strategyIndex = rand() % 2;

// Command Pattern
typedef struct {
    void (*execute)();
} Command;

void executeRandomStrategy() {
    Strategy strategy = strategies[strategyIndex];
    printf("Result: %d\n", strategy.execute(getInstance()->value));
}

Command command = {executeRandomStrategy};

int main() {
    srand(time(NULL));
    command.execute();
    return 0;
}