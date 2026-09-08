#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int instanceCount;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instanceCount < MAX_INSTANCES) {
        instance.instanceCount++;
        instance.data = rand() % 100;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategy1(int data) {
    printf("Strategy 1: Data multiplied by 2 = %d\n", data * 2);
}

void strategy2(int data) {
    printf("Strategy 2: Data divided by 3 = %d\n", data / 3);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy strategies[] = {strategy1, strategy2};
    int strategyIndex = rand() % 2;

    strategies[strategyIndex](singleton->data);

    return 0;
}