#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SingletonInstance Singleton* getInstance()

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

// Strategy Pattern
typedef void (*Strategy)(int, int);

void StrategyA(int a, int b) {
    printf("Strategy A: %d + %d = %d\n", a, b, a + b);
}

void StrategyB(int a, int b) {
    printf("Strategy B: %d * %d = %d\n", a, b, a * b);
}

// Context Pattern
class Context {
private:
    Strategy strategy;
public:
    Context(Strategy strategy) : strategy(strategy) {}
    void executeStrategy(int a, int b) {
        strategy(a, b);
    }
};

int main() {
    srand(time(NULL));

    SingletonInstance->getInstance();

    int a = rand() % 100;
    int b = rand() % 100;

    Strategy strategy = rand() % 2 ? StrategyA : StrategyB;

    Context context(strategy);
    context.executeStrategy(a, b);

    return 0;
}