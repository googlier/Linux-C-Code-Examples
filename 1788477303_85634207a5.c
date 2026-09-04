#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int instance = 0;

int* getInstance() {
    if(instance == 0) {
        instance = 1;
        return &instance;
    } else {
        return NULL;
    }
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing strategy A\n");
}

void strategyB() {
    printf("Executing strategy B\n");
}

void executeStrategy(Strategy* strategy) {
    strategy->execute();
}

int main() {
    srand(time(0));
    int* instance = getInstance();
    if(instance) {
        Strategy strategies[2] = {{strategyA}, {strategyB}};
        int choice = rand() % 2;
        executeStrategy(&strategies[choice]);
    } else {
        printf("Singleton instance already created\n");
    }
    return 0;
}