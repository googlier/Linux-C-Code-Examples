#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance_count < MAX_INSTANCES) {
        instance.value = rand() % 100;
        instance.instance_count++;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy* chooseStrategy(int choice) {
    if (choice == 0) {
        return (Strategy*)&strategyA;
    } else {
        return (Strategy*)&strategyB;
    }
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int choice = rand() % 2;
    Strategy* strategy = chooseStrategy(choice);
    strategy->execute();

    return 0;
}