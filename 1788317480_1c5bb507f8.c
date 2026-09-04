#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
typedef struct {
    int data;
    int* array;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.array = (int*)malloc(sizeof(int) * MAX_NUM);
        for (int i = 0; i < MAX_NUM; i++) {
            instance.array[i] = rand() % 100;
        }
        instance.data = instance.array[0];
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void printNumber(int num) {
    printf("Number: %d\n", num);
}

void printSum(int num) {
    printf("Sum of digits: %d\n", num % 10 + (num / 10) % 10 + (num / 100) % 10);
}

Strategy* createStrategy(char* type) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (strcmp(type, "printNumber") == 0) {
        strategy->execute = printNumber;
    } else if (strcmp(type, "printSum") == 0) {
        strategy->execute = printSum;
    } else {
        strategy->execute = NULL;
    }
    return strategy;
}

// Factory Design Pattern
typedef struct {
    Strategy* (*createStrategy)(char*);
} StrategyFactory;

StrategyFactory* getFactory() {
    static StrategyFactory factory;
    factory.createStrategy = createStrategy;
    return &factory;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    int randomIndex = rand() % MAX_NUM;
    int randomValue = singleton->array[randomIndex];
    singleton->data = randomValue;

    StrategyFactory* factory = getFactory();
    Strategy* strategy = factory->createStrategy("printSum");
    if (strategy != NULL) {
        strategy->execute(randomValue);
    }

    return 0;
}