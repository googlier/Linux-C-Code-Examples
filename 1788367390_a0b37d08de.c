#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100; // Random value initialization
    }
    return instance;
}

// Strategy design pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void printSquare(int x) {
    printf("Square of %d is %d\n", x, x * x);
}

void printCube(int x) {
    printf("Cube of %d is %d\n", x, x * x * x);
}

Strategy* getStrategy(char* type) {
    if (strcmp(type, "square") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = printSquare;
        return strategy;
    } else if (strcmp(type, "cube") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = printCube;
        return strategy;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton value: %d\n", singletonInstance->value);

    Strategy* strategy = getStrategy("square");
    strategy->execute(singletonInstance->value);

    strategy = getStrategy("cube");
    strategy->execute(singletonInstance->value);

    free(strategy);
    free(singletonInstance);

    return 0;
}