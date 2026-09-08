#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    static struct Singleton* instance;
    int data;
    Singleton(int d) : data(d) {}
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance(int data) {
    if (instance == NULL) {
        instance = new Singleton(data);
    }
    return instance;
}

// Factory Pattern
typedef struct {
    int (*create)(int);
} Factory;

int createInstance(int data) {
    return data;
}

Factory factory = {createInstance};

// Strategy Pattern
typedef struct {
    void (*operation)(int);
} Strategy;

void strategyA(int data) {
    printf("Operation A: %d\n", data);
}

void strategyB(int data) {
    printf("Operation B: %d\n", data);
}

Strategy strategies[2] = {strategyA, strategyB};

int main() {
    srand(time(NULL));
    int data = rand() % 100;

    struct Singleton* singletonInstance = getInstance(data);
    printf("Singleton Data: %d\n", singletonInstance->data);

    int factoryData = factory.create(data);
    printf("Factory Data: %d\n", factoryData);

    int strategyIndex = rand() % 2;
    strategies[strategyIndex](data);

    return 0;
}