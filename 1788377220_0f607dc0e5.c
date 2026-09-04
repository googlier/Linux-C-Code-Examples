#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A: %d * 2 = %d\n", num, num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d + 10 = %d\n", num, num + 10);
}

void executeStrategy(Strategy* strategy, int num) {
    strategy->execute(num);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy* strategies[2];
    strategies[0] = (Strategy*)malloc(sizeof(Strategy));
    strategies[1] = (Strategy*)malloc(sizeof(Strategy));
    strategies[0].execute = strategyA;
    strategies[1].execute = strategyB;

    int num = singleton->value;
    executeStrategy(strategies[num % 2], num);

    for (int i = 0; i < 2; i++) {
        free(strategies[i]);
    }

    free(singleton);

    return 0;
}