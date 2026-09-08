#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES];
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instances[count].data = rand() % 100;
        count++;
    }
    return instances;
}

// Strategy design pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data);
}

Strategy* getStrategy(char* type) {
    if (strcmp(type, "A") == 0) {
        static Strategy strategy = {strategyA};
        return &strategy;
    } else if (strcmp(type, "B") == 0) {
        static Strategy strategy = {strategyB};
        return &strategy;
    }
    return NULL;
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy* strategy = getStrategy("A");
    strategy->execute(singleton->data);

    strategy = getStrategy("B");
    strategy->execute(singleton->data);

    return 0;
}