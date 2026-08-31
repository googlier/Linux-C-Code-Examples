```c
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

// Factory Method Design Pattern
typedef struct {
    void (*create)();
} FactoryMethod;

typedef struct {
    FactoryMethod method;
} ConcreteFactory;

void createProductA() {
    Singleton* singleton = getInstance();
    printf("Product A: %d\n", singleton->value);
}

void createProductB() {
    Singleton* singleton = getInstance();
    printf("Product B: %d\n", singleton->value);
}

FactoryMethod productA = {createProductA};
FactoryMethod productB = {createProductB};

ConcreteFactory factoryA = {productA};
ConcreteFactory factoryB = {productB};

int main() {
    srand(time(0));
    FactoryMethod* factory = rand() % 2 ? &productA : &productB;
    factory->create();
    return 0;
}
```