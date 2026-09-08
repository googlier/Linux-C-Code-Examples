#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int instanceCount;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instanceCount >= MAX_INSTANCES) {
        printf("Too many instances\n");
        exit(1);
    }
    instance.instanceCount++;
    return &instance;
}

// Strategy Pattern
typedef struct Strategy Strategy;

struct Strategy {
    void (*execute)(void);
};

void strategyA(void) {
    printf("Executing Strategy A\n");
}

void strategyB(void) {
    printf("Executing Strategy B\n");
}

void strategyC(void) {
    printf("Executing Strategy C\n");
}

Strategy strategyArray[] = { {strategyA}, {strategyB}, {strategyC} };

Strategy* getStrategy(int index) {
    if (index < 0 || index >= sizeof(strategyArray) / sizeof(strategyArray[0])) {
        printf("Invalid strategy index\n");
        exit(1);
    }
    return &strategyArray[index];
}

int main(void) {
    srand(time(NULL));
    int instanceCount = getInstance()->instanceCount;
    printf("Singleton instance count: %d\n", instanceCount);

    int strategyIndex = rand() % sizeof(strategyArray) / sizeof(strategyArray[0]);
    Strategy* strategy = getStrategy(strategyIndex);
    strategy->execute();

    return 0;
}