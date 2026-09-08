#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    int (*create)(int);
} Factory;

int createValue(int v) {
    return v;
}

void setFactory(Factory* factory, int (*createFunc)(int)) {
    factory->create = createFunc;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void addOne(int v) {
    printf("Result: %d\n", v + 1);
}

void multiplyByTwo(int v) {
    printf("Result: %d\n", v * 2);
}

void setStrategy(Strategy* strategy, void (*func)(int)) {
    strategy->execute = func;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    
    // Singleton
    Singleton* singleton = getInstance();
    singleton->value = randomValue;
    
    // Factory Method
    Factory factory;
    setFactory(&factory, createValue);
    int createdValue = factory.create(randomValue);
    
    // Strategy
    Strategy strategy;
    if (createdValue % 2 == 0) {
        setStrategy(&strategy, addOne);
    } else {
        setStrategy(&strategy, multiplyByTwo);
    }
    strategy.execute(createdValue);
    
    return 0;
}