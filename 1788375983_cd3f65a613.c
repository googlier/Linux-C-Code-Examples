#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer Observer;
typedef void (*UpdateFunc)(Observer*, int);

typedef struct {
    UpdateFunc update;
    int value;
} Observer;

void attach(Observer* observer, UpdateFunc func) {
    observer->update = func;
}

void notifyObservers(int value) {
    static Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->value = value;
    observer->update(observer, value);
}

// Strategy Design Pattern
typedef void (*StrategyFunc)(int);

typedef struct {
    StrategyFunc strategy;
} Context;

void strategyA(int value) {
    printf("Strategy A: %d\n", value * value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value * value * value);
}

void executeStrategy(Context* context, int value) {
    context->strategy(value);
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    Observer* observer = (Observer*)malloc(sizeof(Observer));
    attach(observer, [](Observer* obs, int value) {
        printf("Observer Received: %d\n", value);
    });

    Context* context = (Context*)malloc(sizeof(Context));
    context->strategy = strategyA;
    executeStrategy(context, singletonInstance->data);

    notifyObservers(singletonInstance->data);

    return 0;
}