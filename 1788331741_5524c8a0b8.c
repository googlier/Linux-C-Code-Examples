#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand();
        instance->instance_count = 1;
    } else {
        instance->instance_count++;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy* getStrategy(int choice) {
    if (choice == 1) {
        return (Strategy*)strategyA;
    } else {
        return (Strategy*)strategyB;
    }
}

int main() {
    srand(time(0));

    // Singleton Usage
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);
    printf("Number of Instances: %d\n", singleton->instance_count);

    // Strategy Usage
    int choice = rand() % 2 + 1;
    Strategy* strategy = getStrategy(choice);
    strategy->execute();

    return 0;
}