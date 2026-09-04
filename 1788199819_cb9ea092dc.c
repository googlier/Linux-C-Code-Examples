#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int num) {
    printf("Strategy 1: %d\n", num * 2);
}

void strategy2(int num) {
    printf("Strategy 2: %d\n", num * 3);
}

void strategy3(int num) {
    printf("Strategy 3: %d\n", num * 4);
}

// Context Design Pattern
typedef struct Context {
    Strategy* strategy;
    int num;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy->execute(context->num);
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategies[] = { { strategy1 }, { strategy2 }, { strategy3 } };
    Context context;
    context.num = singleton->value;

    int choice = rand() % 3;
    setStrategy(&context, &strategies[choice]);
    executeStrategy(&context);

    return 0;
}