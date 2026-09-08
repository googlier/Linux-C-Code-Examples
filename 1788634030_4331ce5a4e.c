#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.data = rand() % 100;
        instance.instance = &instance;
    }
    return instance.instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Executing Strategy B: %d\n", data);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy strategies[2] = { {strategyA}, {strategyB} };
    int choice = rand() % 2;
    strategies[choice].execute(singleton->data);

    return 0;
}