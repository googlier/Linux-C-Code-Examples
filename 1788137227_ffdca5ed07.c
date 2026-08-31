```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategy1(int data) {
    printf("Executing strategy 1 with data: %d\n", data);
}

void strategy2(int data) {
    printf("Executing strategy 2 with data: %d\n", data);
}

void executeStrategy(Strategy* strategy, int data) {
    strategy->execute(data);
}

int main() {
    srand(time(NULL));

    // Create Singleton instance
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Choose random strategy
    Strategy strategies[] = { {strategy1}, {strategy2} };
    int strategyIndex = rand() % 2;
    Strategy* chosenStrategy = &strategies[strategyIndex];

    // Execute chosen strategy with random data
    executeStrategy(chosenStrategy, singleton->data);

    return 0;
}
```