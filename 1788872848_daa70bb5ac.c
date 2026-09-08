#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int instance = 0;
static int* getInstance() {
    if(instance == 0) {
        instance = 1;
        return &instance;
    } else {
        return NULL;
    }
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A executed: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B executed: %d\n", value);
}

Strategy strategies[] = {strategyA, strategyB};
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

int main() {
    srand(time(NULL));

    int* instancePtr = getInstance();
    if(instancePtr != NULL) {
        printf("Singleton instance created\n");

        int randomStrategy = rand() % strategyCount;
        strategies[randomStrategy](42);
    } else {
        printf("Singleton instance already exists\n");
    }

    return 0;
}