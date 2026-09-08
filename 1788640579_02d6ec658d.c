#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Pattern Implementation
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.data = rand() % MAX;
        instance.instance = &instance;
    }
    return instance.instance;
}

// Strategy Pattern Implementation
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    Singleton* singleton = getInstance();
    printf("Executing Strategy A with data: %d\n", singleton->data);
}

void strategyB() {
    Singleton* singleton = getInstance();
    printf("Executing Strategy B with data: %d\n", singleton->data);
}

void executeStrategy(Strategy* strategy) {
    strategy->execute();
}

int main() {
    srand(time(0));

    Strategy* strategies[] = {&(Strategy){strategyA}, &(Strategy){strategyB}};
    int choice = rand() % 2;

    executeStrategy(&strategies[choice]);

    return 0;
}