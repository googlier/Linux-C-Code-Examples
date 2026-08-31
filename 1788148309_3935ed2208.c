#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if(instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Pattern
typedef void (*Strategy)();

void strategyA() {
    struct Singleton* instance = getInstance();
    printf("Strategy A: %d\n", instance->value);
}

void strategyB() {
    struct Singleton* instance = getInstance();
    printf("Strategy B: %d\n", instance->value * 2);
}

int main() {
    srand(time(0));

    Strategy strategies[] = {strategyA, strategyB};
    int numStrategies = sizeof(strategies) / sizeof(strategies[0]);

    for(int i = 0; i < 5; i++) {
        strategies[rand() % numStrategies]();
    }

    return 0;
}