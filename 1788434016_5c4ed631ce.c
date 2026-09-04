#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int count = 0;
    if (count < MAX_INSTANCES) {
        count++;
        instance.value = rand() % 100;
    }
    return &instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void add(int a) {
    printf("Added: %d\n", a);
}

void subtract(int a) {
    printf("Subtracted: %d\n", a);
}

void executeStrategy(Strategy* strategy, int a) {
    strategy->execute(a);
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Strategy Pattern Usage
    Strategy strategies[2];
    strategies[0].execute = add;
    strategies[1].execute = subtract;

    executeStrategy(&strategies[rand() % 2], singleton->value);

    return 0;
}