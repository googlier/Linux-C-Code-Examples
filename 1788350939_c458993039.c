#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    int (*execute)(int);
} Strategy;

int strategyA(int x) {
    return x + 5;
}

int strategyB(int x) {
    return x * 2;
}

void context(int (*strategy)(int), int value) {
    printf("%d\n", strategy(value));
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy strategies[2] = {strategyA, strategyB};
    int randomStrategy = rand() % 2;
    context(strategies[randomStrategy], singleton->data);

    free(singleton);

    return 0;
}