#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    static struct Singleton* instance;
    int value;
    Singleton() { value = rand() % 100; }
};
struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (Singleton::instance == NULL) {
        Singleton::instance = new Singleton();
    }
    return Singleton::instance;
}

// Strategy Design Pattern
typedef int (*Strategy)(int);

int strategyA(int a) {
    return a * 2;
}

int strategyB(int a) {
    return a * 3;
}

int strategyC(int a) {
    return a * 4;
}

// Context
typedef struct {
    Strategy strategy;
} Context;

void setStrategy(Context* ctx, Strategy strategy) {
    ctx->strategy = strategy;
}

int executeStrategy(Context* ctx, int a) {
    return ctx->strategy(a);
}

int main() {
    srand(time(NULL));

    Context ctx;
    setStrategy(&ctx, strategyA);

    struct Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    int result = executeStrategy(&ctx, singleton->value);
    printf("Result: %d\n", result);

    return 0;
}