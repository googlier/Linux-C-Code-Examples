#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SingletonClassName Singleton
#define SingletonClassName_Ctor SingletonConstructor
#define SingletonClassName_Init SingletonInitialize
#define SingletonClassName_Dtor SingletonDestructor

typedef struct Singleton {
    int data;
} Singleton;

Singleton* SingletonClassName = NULL;

Singleton* SingletonClassName_Ctor() {
    if (SingletonClassName == NULL) {
        SingletonClassName = (Singleton*)malloc(sizeof(Singleton));
        SingletonClassName_Init();
    }
    return SingletonClassName;
}

void SingletonClassName_Init() {
    SingletonClassName->data = rand() % 100;
}

void SingletonClassName_Dtor() {
    free(SingletonClassName);
    SingletonClassName = NULL;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void StrategyA_execute() {
    Singleton* instance = SingletonClassName_Ctor();
    printf("Strategy A executed, data: %d\n", instance->data);
    SingletonClassName_Dtor();
}

void StrategyB_execute() {
    Singleton* instance = SingletonClassName_Ctor();
    printf("Strategy B executed, data: %d\n", instance->data);
    SingletonClassName_Dtor();
}

int main() {
    srand(time(NULL));
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    int choice = rand() % 2;

    if (choice == 0) {
        strategy->execute = StrategyA_execute;
    } else {
        strategy->execute = StrategyB_execute;
    }

    strategy->execute();

    free(strategy);

    return 0;
}