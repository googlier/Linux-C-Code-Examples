#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    struct Singleton *instance;
};

struct Singleton* getInstance() {
    static struct Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int);

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    struct Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Strategy Pattern Usage
    Strategy strategy = rand() % 2 == 0 ? strategyA : strategyB;
    strategy(singleton->value);

    return 0;
}