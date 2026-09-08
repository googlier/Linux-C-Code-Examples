#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define INSTANCE Singleton::getInstance()

class Singleton {
public:
    static Singleton& getInstance() {
        static Singleton instance;
        return instance;
    }

    void doSomething() {
        printf("Singleton doing something\n");
    }

private:
    Singleton() {}
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
};

// Strategy design pattern
typedef void (*StrategyFunction)();

class Strategy {
public:
    Strategy(StrategyFunction func) : func(func) {}
    void execute() {
        func();
    }

private:
    StrategyFunction func;
};

void strategy1() {
    printf("Executing strategy 1\n");
}

void strategy2() {
    printf("Executing strategy 2\n");
}

int main() {
    srand(time(0));
    int choice = rand() % 2 + 1;

    Strategy* strategy;
    if (choice == 1) {
        strategy = new Strategy(strategy1);
    } else {
        strategy = new Strategy(strategy2);
    }

    strategy->execute();
    INSTANCE.doSomething();

    delete strategy;

    return 0;
}