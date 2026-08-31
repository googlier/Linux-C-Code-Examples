#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern interface
typedef struct strategy {
    void (*execute)();
} strategy;

// Concrete strategy A
typedef struct strategyA {
    strategy base;
} strategyA;

void executeA(strategyA *s) {
    printf("Executing strategy A\n");
}

// Concrete strategy B
typedef struct strategyB {
    strategy base;
} strategyB;

void executeB(strategyB *s) {
    printf("Executing strategy B\n");
}

// Context that uses a strategy
typedef struct context {
    strategy *s;
} context;

void setStrategy(context *c, strategy *s) {
    c->s = s;
}

void executeContext(context *c) {
    c->s->execute();
}

int main() {
    srand(time(NULL));

    // Initialize strategies
    strategyA sa;
    sa.base.execute = (void (*)(void *))executeA;

    strategyB sb;
    sb.base.execute = (void (*)(void *))executeB;

    // Initialize context
    context c;

    // Randomly choose a strategy
    if (rand() % 2 == 0) {
        setStrategy(&c, (strategy *)&sa);
    } else {
        setStrategy(&c, (strategy *)&sb);
    }

    // Execute the selected strategy
    executeContext(&c);

    return 0;
}