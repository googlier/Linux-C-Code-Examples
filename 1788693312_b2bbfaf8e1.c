#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int data;
    int (*increment)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.data == 0) {
        instance.increment = &increment;
    }
    return &instance;
}

int increment(Singleton* instance) {
    instance->data++;
    return instance->data;
}

// Strategy Pattern Implementation
typedef struct {
    void (*execute)(void);
} Strategy;

void strategy1() {
    printf("Executing Strategy 1\n");
}

void strategy2() {
    printf("Executing Strategy 2\n");
}

Strategy strategies[] = {strategy1, strategy2};

// Factory Pattern Implementation
Strategy* getStrategy(int choice) {
    if (choice < 0 || choice >= sizeof(strategies)/sizeof(strategies[0])) {
        return NULL;
    }
    return &strategies[choice];
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Singleton* singleton = getInstance();
    singleton->increment(singleton);

    Strategy* strategy = getStrategy(choice);
    if (strategy) {
        strategy->execute();
    }

    return 0;
}