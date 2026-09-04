#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE(obj) ((obj*)Singleton::getInstance())

class Singleton {
private:
    static Singleton* instance;
    Singleton() {}

public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
};

Singleton* Singleton::instance = NULL;

// Strategy Design Pattern
typedef void (*StrategyFunc)(int);

void strategyA(int x) {
    printf("Executing Strategy A with value: %d\n", x);
}

void strategyB(int x) {
    printf("Executing Strategy B with value: %d\n", x);
}

StrategyFunc chooseStrategy(int x) {
    return (x % 2 == 0) ? strategyA : strategyB;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton* singletonInstance = SINGLETON_INSTANCE(singletonInstance);
    StrategyFunc strategy = chooseStrategy(randomValue);
    strategy(randomValue);

    return 0;
}