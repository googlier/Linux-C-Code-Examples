#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance(int value) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = value;
    }
    return instance;
}

// Strategy Design Pattern
typedef void (*Strategy)();

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

// Context Design Pattern
struct Context {
    Strategy strategy;
};

void executeStrategy(struct Context* context) {
    context->strategy();
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    struct Singleton* singleton = getInstance(randomValue);
    printf("Singleton value: %d\n", singleton->value);

    struct Context context;
    int randomStrategy = rand() % 2;
    if (randomStrategy == 0) {
        context.strategy = strategyA;
    } else {
        context.strategy = strategyB;
    }

    executeStrategy(&context);

    return 0;
}