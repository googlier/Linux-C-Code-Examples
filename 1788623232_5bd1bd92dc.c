#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

void setStrategy(Strategy* s, int (*func)(int, int)) {
    s->execute = func;
}

// Factory Design Pattern
typedef struct {
    Strategy* strategies[2];
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->strategies[0] = (Strategy*)malloc(sizeof(Strategy));
    factory->strategies[1] = (Strategy*)malloc(sizeof(Strategy));
    setStrategy(factory->strategies[0], add);
    setStrategy(factory->strategies[1], subtract);
    return factory;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Factory* factory = createFactory();
    int a = rand() % 100;
    int b = rand() % 100;
    printf("a: %d, b: %d\n", a, b);

    int choice = rand() % 2;
    int result = factory->strategies[choice]->execute(a, b);
    printf("Result: %d\n", result);

    free(factory->strategies[0]);
    free(factory->strategies[1]);
    free(factory);

    return 0;
}