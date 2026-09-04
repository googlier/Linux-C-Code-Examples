#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int count = 0;
    if (count < MAX_INSTANCES) {
        count++;
        instance.data = rand() % 100;
    }
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Executing strategy A: %d\n", num);
}

void strategyB(int num) {
    printf("Executing strategy B: %d\n", num);
}

Strategy strategies[] = {strategyA, strategyB};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    Strategy* strategy = &strategies[choice];
    int num = rand() % 100;

    Singleton* instance = getInstance();
    printf("Singleton Data: %d\n", instance->data);

    strategy->execute(num);

    return 0;
}