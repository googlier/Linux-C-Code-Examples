#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int id;
    int count;
    int instances[MAX_INSTANCES];
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        srand(time(NULL));
        instance.id = rand() % 100;
        instance.count = 0;
        initialized = 1;
    }

    if (instance.count < MAX_INSTANCES) {
        instance.instances[instance.count++] = instance.id;
    }

    return &instance;
}

// Strategy Design Pattern
typedef struct {
    int (*execute)(int);
} Strategy;

int strategyA(int x) {
    return x * 2;
}

int strategyB(int x) {
    return x + 3;
}

Strategy strategies[] = {strategyA, strategyB};
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

int getStrategy(int index) {
    return strategies[index % strategyCount](index);
}

int main() {
    Singleton* singleton = getInstance();
    int strategyIndex = singleton->id % strategyCount;
    int result = getStrategy(strategyIndex);

    printf("Singleton ID: %d\n", singleton->id);
    printf("Strategy Result: %d\n", result);

    return 0;
}