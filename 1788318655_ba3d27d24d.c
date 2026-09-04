#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct Singleton {
    int id;
} Singleton;

Singleton* getInstance(int id) {
    static Singleton instances[MAX_OBJECTS];
    static int count = 0;
    if (count < MAX_OBJECTS) {
        instances[count].id = id;
        count++;
        return &instances[count - 1];
    }
    return NULL;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A: %d * 2 = %d\n", num, num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d + 5 = %d\n", num, num + 5);
}

Strategy strategies[] = { {strategyA}, {strategyB} };

// Factory Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Factory factory = {strategies};

Strategy* createStrategy(int num) {
    return factory.createStrategy(num);
}

int main() {
    srand(time(NULL));
    int id = rand() % 10;
    Singleton* instance = getInstance(id);
    if (instance) {
        printf("Singleton Instance ID: %d\n", instance->id);
    } else {
        printf("Singleton Instance Creation Failed\n");
    }

    int strategyIndex = rand() % 2;
    Strategy* strategy = createStrategy(strategyIndex);
    strategy->execute(id);

    return 0;
}