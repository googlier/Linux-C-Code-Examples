#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*getData)(void*);
    void (*setData)(void*, int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = 0;
        instance.getData = [](void* obj) -> int {
            Singleton* instance = (Singleton*)obj;
            return instance->data;
        };
        instance.setData = [](void* obj, int value) {
            Singleton* instance = (Singleton*)obj;
            instance->data = value;
        };
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*operation)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data);
}

int main() {
    srand(time(0));
    int choice = rand() % 2;

    Strategy strategy;
    if (choice == 0) {
        strategy.operation = strategyA;
    } else {
        strategy.operation = strategyB;
    }

    Singleton* singleton = getInstance();
    singleton->setData(singleton, 42);
    int data = singleton->getData(singleton);
    strategy.operation(data);

    return 0;
}