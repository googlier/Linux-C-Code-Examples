#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL

class Singleton {
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    void showMessage() {
        printf("Hello, I am a Singleton!\n");
    }

private:
    Singleton() {}
};

// Strategy Design Pattern
typedef void (*StrategyFunc)();

class Strategy {
public:
    Strategy(StrategyFunc func) : func(func) {}

    void execute() {
        func();
    }

private:
    StrategyFunc func;
};

void strategy1() {
    printf("Executing Strategy 1\n");
}

void strategy2() {
    printf("Executing Strategy 2\n");
}

int main() {
    srand(time(NULL));

    // Singleton Usage
    Singleton* singleton = Singleton::getInstance();
    singleton->showMessage();

    // Strategy Usage
    Strategy* strategy;
    int choice = rand() % 2 + 1;
    if (choice == 1) {
        strategy = new Strategy(strategy1);
    } else {
        strategy = new Strategy(strategy2);
    }
    strategy->execute();

    return 0;
}