#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int instance_count = 0;
    if (instance_count < MAX_INSTANCES) {
        instance[instance_count].data = rand() % 100;
        instance_count++;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing Strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing Strategy B with data: %d\n", data);
}

Strategy strategies[] = { {strategyA}, {strategyB} };
int strategy_count = sizeof(strategies) / sizeof(strategies[0]);

// Factory Design Pattern
typedef Singleton* (*FactoryFunction)();

FactoryFunction getFactoryFunction(int index) {
    static FactoryFunction factoryFunctions[] = {getInstance};
    return factoryFunctions[index];
}

// Main Function
int main() {
    srand(time(NULL));
    FactoryFunction factoryFunction = getFactoryFunction(rand() % 1);
    Singleton* singleton = factoryFunction();
    int strategyIndex = rand() % strategy_count;
    Strategy* strategy = &strategies[strategyIndex];
    strategy->execute(singleton->data);
    return 0;
}