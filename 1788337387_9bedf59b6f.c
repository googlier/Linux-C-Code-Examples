#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void printData() {
    Singleton *singleton = getInstance();
    printf("Data: %d\n", singleton->data);
}

void executeStrategy(Strategy *strategy) {
    if (strategy != NULL) {
        strategy->execute();
    }
}

int main() {
    srand(time(NULL));

    Strategy strategy = {printData};
    executeStrategy(&strategy);

    return 0;
}