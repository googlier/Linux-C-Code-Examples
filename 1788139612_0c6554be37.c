```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance[MAX_INSTANCE] = {NULL};
    if (instance[0] == NULL) {
        instance[0] = (Singleton*)malloc(sizeof(Singleton));
        instance[0]->value = rand() % 100;
    }
    return instance[0];
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A executed: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B executed: %d\n", value);
}

// Context Design Pattern
typedef struct {
    Strategy* strategy;
    int value;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute(context->value);
    }
}

int main() {
    srand(time(NULL));

    Context context;
    context.value = getInstance()->value;

    Strategy* strategy = (rand() % 2 == 0) ? (Strategy*)&strategyA : (Strategy*)&strategyB;
    setStrategy(&context, strategy);

    executeStrategy(&context);

    return 0;
}
```