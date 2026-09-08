#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instances[MAX_INSTANCES];
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instances[count].data = value;
        count++;
    }
    return instances;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void add(int value) {
    printf("Adding: %d\n", value);
}

void subtract(int value) {
    printf("Subtracting: %d\n", value);
}

Strategy strategies[] = {
    {add},
    {subtract}
};

void executeStrategy(Strategy* strategy, int value) {
    strategy->execute(value);
}

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
} Observer;

void displayUpdate(int value) {
    printf("Update received: %d\n", value);
}

Observer observers[] = {
    {displayUpdate}
};

void notifyObservers(int value) {
    for (int i = 0; i < sizeof(observers) / sizeof(observers[0]); i++) {
        observers[i].update(value);
    }
}

int main() {
    srand(time(NULL));

    int value = rand() % 100;

    Singleton* instance = getInstance(value);
    printf("Singleton data: %d\n", instance->data);

    Strategy* strategy = &strategies[rand() % sizeof(strategies) / sizeof(strategies[0])];
    executeStrategy(strategy, value);

    notifyObservers(value);

    return 0;
}