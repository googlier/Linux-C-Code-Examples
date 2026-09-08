#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL

class Singleton {
private:
    Singleton() {}
    Singleton(const Singleton&) {}
    Singleton& operator=(const Singleton&) {}
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
};

// Strategy Design Pattern
typedef void (*Strategy)(int);

class Context {
private:
    Strategy strategy;
public:
    Context(Strategy s) : strategy(s) {}
    void executeStrategy(int num) {
        strategy(num);
    }
};

void strategyA(int num) {
    printf("Strategy A: %d\n", num);
}

void strategyB(int num) {
    printf("Strategy B: %d\n", num);
}

int main() {
    Singleton* singleton = Singleton::getInstance();
    printf("Singleton instance created\n");

    Context contextA(strategyA);
    Context contextB(strategyB);

    int number = rand() % 100;
    printf("Random number: %d\n", number);

    contextA.executeStrategy(number);
    contextB.executeStrategy(number);

    return 0;
}