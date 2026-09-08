#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing Strategy A\n");
}

void strategyB(void) {
    printf("Executing Strategy B\n");
}

Strategy* createStrategy(char* strategyType) {
    if (strcmp(strategyType, "A") == 0) {
        Strategy* s = (Strategy*)malloc(sizeof(Strategy));
        s->execute = strategyA;
        return s;
    } else if (strcmp(strategyType, "B") == 0) {
        Strategy* s = (Strategy*)malloc(sizeof(Strategy));
        s->execute = strategyB;
        return s;
    }
    return NULL;
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute();
    }
}

int main() {
    srand(time(NULL));
    Context context;
    char strategyType = rand() % 2 == 0 ? 'A' : 'B';
    Strategy* strategy = createStrategy(&strategyType);
    setStrategy(&context, strategy);
    executeStrategy(&context);
    free(strategy);
    return 0;
}