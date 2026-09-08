#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct {
    int id;
    int data;
    int instance_count;
} Singleton;

Singleton* getInstance(int id) {
    static Singleton instances[MAX_INSTANCES];
    if (id >= MAX_INSTANCES) return NULL;
    if (instances[id].instance_count == 0) {
        instances[id].id = id;
        instances[id].data = rand() % 100;
        instances[id].instance_count = 1;
    }
    return &instances[id];
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: Data = %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: Data = %d\n", data);
}

void executeStrategy(Strategy* strategy, int data) {
    strategy->execute(data);
}

int main() {
    srand(time(NULL));
    int id = rand() % MAX_INSTANCES;
    Singleton* instance = getInstance(id);
    if (instance != NULL) {
        printf("Singleton Instance ID = %d, Data = %d\n", instance->id, instance->data);
    } else {
        printf("Failed to get Singleton instance\n");
    }

    Strategy* strategies[] = {strategyA, strategyB};
    int strategy_index = rand() % 2;
    executeStrategy(strategies[strategy_index], instance->data);

    return 0;
}