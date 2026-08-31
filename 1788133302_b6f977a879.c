```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A: %d * 2 = %d\n", num, num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d + 5 = %d\n", num, num + 5);
}

// Context using strategy pattern
typedef struct Context {
    Strategy* strategy;
} Context;

void Context_setStrategy(Context* ctx, Strategy* strategy) {
    ctx->strategy = strategy;
}

void Context_execute(Context* ctx, int num) {
    ctx->strategy->execute(num);
}

int main() {
    srand(time(0));
    int randomNum = rand() % 100;
    Context ctx;
    Strategy* strategy;

    if (rand() % 2 == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyA;
    } else {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyB;
    }

    Context_setStrategy(&ctx, strategy);
    Context_execute(&ctx, randomNum);

    free(strategy);
    return 0;
}
```