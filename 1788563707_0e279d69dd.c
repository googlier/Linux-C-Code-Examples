#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = NULL;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int strategy1(int x) {
    return x * x;
}

int strategy2(int x) {
    return x + 10;
}

void executeStrategy(Strategy* strategy, int x) {
    printf("Result: %d\n", strategy->execute(x));
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy strategy1Instance;
    strategy1Instance.execute = strategy1;
    Strategy strategy2Instance;
    strategy2Instance.execute = strategy2;

    executeStrategy(&strategy1Instance, singleton->data);
    executeStrategy(&strategy2Instance, singleton->data);

    free(singleton);
    return 0;
}