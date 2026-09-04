#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void add(int a) {
    printf("Result: %d + %d\n", getInstance()->value, a);
}

void subtract(int a) {
    printf("Result: %d - %d\n", getInstance()->value, a);
}

Strategy* createStrategy(char* type) {
    if (strcmp(type, "add") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = add;
        return strategy;
    } else if (strcmp(type, "subtract") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = subtract;
        return strategy;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    Strategy* strategy = createStrategy("add");
    strategy->execute(5);

    strategy = createStrategy("subtract");
    strategy->execute(3);

    free(strategy);

    return 0;
}