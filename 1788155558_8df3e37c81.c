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
    void (*operation)(int);
} Strategy;

void operationA(int num) {
    printf("Operation A: %d\n", num);
}

void operationB(int num) {
    printf("Operation B: %d\n", num);
}

void executeStrategy(Strategy* strategy, int num) {
    if (strategy != NULL) {
        strategy->operation(num);
    }
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy strategies[2] = { { operationA }, { operationB } };
    int choice = rand() % 2;
    executeStrategy(&strategies[choice], singleton->data);

    free(singleton);
    return 0;
}