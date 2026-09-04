#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton {
    int value;
    struct Singleton* instance;
} *instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value * value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value + 10);
}

Strategy* createStrategy(char* type) {
    if (strcmp(type, "A") == 0) {
        return (Strategy*)strategyA;
    } else if (strcmp(type, "B") == 0) {
        return (Strategy*)strategyB;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy* strategy = createStrategy("A");
    strategy(singleton->value);

    strategy = createStrategy("B");
    strategy(singleton->value);

    return 0;
}