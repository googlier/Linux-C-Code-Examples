#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
struct Singleton {
    static struct Singleton* instance;
    int value;
    Singleton(int v) : value(v) {}
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getSingletonInstance(int value) {
    if (Singleton::instance == NULL) {
        Singleton::instance = new Singleton(value);
    }
    return Singleton::instance;
}

// Strategy design pattern
typedef void (*Strategy)(int);

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

// Context using strategy
struct Context {
    Strategy strategy;
    void setStrategy(Strategy s) {
        strategy = s;
    }
    void executeStrategy(int value) {
        strategy(value);
    }
};

int main() {
    srand(time(0));
    int randomValue = rand() % 100;

    // Using Singleton
    struct Singleton* singletonInstance = getSingletonInstance(randomValue);
    printf("Singleton Value: %d\n", singletonInstance->value);

    // Using Strategy
    Context context;
    int choice = rand() % 2;
    if (choice == 0) {
        context.setStrategy(strategyA);
    } else {
        context.setStrategy(strategyB);
    }
    context.executeStrategy(randomValue);

    return 0;
}