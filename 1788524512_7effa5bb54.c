#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton design pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy design pattern
typedef struct Strategy {
    void (*operation)(int*);
} Strategy;

void operationA(int* data) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        data[i] += 1;
    }
}

void operationB(int* data) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        data[i] *= 2;
    }
}

void setStrategy(Strategy* strategy, void (*operation)(int*)) {
    strategy->operation = operation;
}

// Factory design pattern
typedef struct Factory {
    Strategy strategies[2];
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->strategies[0].operation = operationA;
    factory->strategies[1].operation = operationB;
    return factory;
}

int main() {
    srand(time(0));
    int* data = (int*)malloc(ARRAY_SIZE * sizeof(int));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        data[i] = rand() % 100;
    }

    Factory* factory = createFactory();
    Strategy* strategy = factory->strategies[rand() % 2];

    strategy->operation(data);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    free(data);
    free(factory);

    return 0;
}