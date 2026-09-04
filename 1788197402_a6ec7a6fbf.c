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
        instance->value = 0;
    }
    return instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int*);
} Strategy;

void strategyA(int* value) {
    *value += 5;
}

void strategyB(int* value) {
    *value *= 2;
}

Strategy* getStrategy(char choice) {
    static Strategy strategies[2];
    if (strategies[0].execute == NULL) {
        strategies[0].execute = strategyA;
        strategies[1].execute = strategyB;
    }
    return &strategies[choice - 'A'];
}

int main() {
    srand(time(0));
    int choice = rand() % 2 + 65; // Randomly choose 'A' or 'B'
    Strategy* strategy = getStrategy(choice);
    Singleton* singleton = getInstance();
    strategy->execute(&singleton->value);
    printf("Value: %d\n", singleton->value);
    free(singleton);
    return 0;
}