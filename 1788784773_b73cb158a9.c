#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void executeAdd(int a) {
    printf("Added: %d\n", a);
}

void executeSubtract(int a) {
    printf("Subtracted: %d\n", a);
}

Strategy strategies[] = { {executeAdd}, {executeSubtract} };
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    int choice = rand() % strategyCount;
    strategies[choice].execute(singleton->instance);
    return 0;
}