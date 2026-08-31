```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing strategy A\n");
}

void strategyB() {
    printf("Executing strategy B\n");
}

Strategy strategies[2] = {strategyA, strategyB};

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, int index) {
    context->strategy = &strategies[index];
}

void executeStrategy(Context *context) {
    context->strategy->execute();
}

int main() {
    srand(time(0));
    Context context;
    int randomIndex = rand() % 2;
    setStrategy(&context, randomIndex);
    executeStrategy(&context);
    return 0;
}
```