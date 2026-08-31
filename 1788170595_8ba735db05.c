#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Pattern
struct Singleton {
    char* message;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton::getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->message = (char*)malloc(256);
        strcpy(instance->message, "Hello, World!");
    }
    return instance;
}

// Strategy Pattern
typedef void (*Strategy)(int);

void strategyA(int number) {
    printf("Strategy A: %d\n", number * 2);
}

void strategyB(int number) {
    printf("Strategy B: %d\n", number * 3);
}

// Factory Pattern
typedef struct StrategyFactory {
    Strategy getStrategy(char* type);
} StrategyFactory;

StrategyFactory* createFactory() {
    StrategyFactory* factory = (StrategyFactory*)malloc(sizeof(StrategyFactory));
    factory->getStrategy = strategyA;
    return factory;
}

// Usage
int main() {
    Singleton* singleton = Singleton::getInstance();
    printf("Singleton Message: %s\n", singleton->message);

    StrategyFactory* factory = createFactory();
    Strategy strategy = factory->getStrategy("A");
    strategy(5);

    free(singleton->message);
    free(singleton);
    free(factory);

    return 0;
}