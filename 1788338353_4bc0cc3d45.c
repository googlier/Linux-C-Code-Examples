#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Pattern
typedef struct {
    int (*create)(int);
} Factory;

Factory* getFactory(int type) {
    static Factory factory;
    factory.create = (type == 1) ? malloc : calloc;
    return &factory;
}

// Strategy Pattern
typedef struct {
    int (*execute)(int, int);
} Strategy;

void setStrategy(Strategy* strategy, int type) {
    if (type == 1) {
        strategy->execute = (int (*)(int, int))add;
    } else {
        strategy->execute = (int (*)(int, int))subtract;
    }
}

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    singleton->value = rand() % 100;

    Factory* factory = getFactory(rand() % 2);
    int* data = factory->create(singleton->value);

    Strategy strategy;
    setStrategy(&strategy, rand() % 2);

    int result = strategy.execute(singleton->value, *data);

    printf("Result: %d\n", result);

    free(data);

    return 0;
}