#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    void (*printData)(int);
} Singleton;

Singleton* instance = NULL;
int instance_count = 0;

Singleton* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->printData = (void (*)(int))printf;
        instance_count++;
    }
    return instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A: %d * 2 = %d\n", num, num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d + 5 = %d\n", num, num + 5);
}

Strategy* strategy = NULL;

void setStrategy(char* type) {
    if (strcmp(type, "A") == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyA;
    } else if (strcmp(type, "B") == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyB;
    }
}

// Main Function
int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    singleton->printData(singleton->data);

    setStrategy("A");
    strategy->execute(singleton->data);

    setStrategy("B");
    strategy->execute(singleton->data);

    return 0;
}