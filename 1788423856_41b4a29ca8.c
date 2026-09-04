#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClassName Singleton
#define SingletonClassNameInstance SingletonInstance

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
typedef void (*Strategy)();

void strategyA() {
    printf("Strategy A\n");
}

void strategyB() {
    printf("Strategy B\n");
}

Strategy strategy = strategyA;

// Factory Pattern
typedef Singleton* (*Factory)();

Singleton* createSingleton() {
    return Singleton::getInstance();
}

Factory factory = createSingleton;

int main() {
    srand(time(NULL));
    int decision = rand() % 3;

    if (decision == 0) {
        strategy = strategyA;
    } else if (decision == 1) {
        strategy = strategyB;
    }

    strategy();

    Singleton* singletonInstance = factory();
    printf("Singleton Instance: %p\n", singletonInstance);

    return 0;
}