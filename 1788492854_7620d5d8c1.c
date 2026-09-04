#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.instance = &instance;
    return instance.instance;
}

void setValue(Singleton* s, int v) {
    s->value = v;
}

int getValue(Singleton* s) {
    return s->value;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Executing strategy A: %d\n", x * 2);
}

void strategyB(int x) {
    printf("Executing strategy B: %d\n", x * 3);
}

// Context using Strategy
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* ctx, Strategy* s) {
    ctx->strategy = s;
}

void executeStrategy(Context* ctx, int x) {
    if (ctx->strategy != NULL) {
        ctx->strategy->execute(x);
    }
}

int main() {
    srand(time(NULL));
    
    int data[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        data[i] = rand() % 100;
    }
    
    Singleton* singleton = getInstance();
    setValue(singleton, 10);
    
    Strategy* strategy = (rand() % 2 == 0) ? (Strategy*)&strategyA : (Strategy*)&strategyB;
    
    Context context;
    setStrategy(&context, strategy);
    
    for (int i = 0; i < ARRAY_SIZE; i++) {
        executeStrategy(&context, data[i]);
    }
    
    printf("Singleton Value: %d\n", getValue(singleton));
    
    return 0;
}