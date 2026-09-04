#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance_count < MAX_INSTANCE) {
        instance.instance_count++;
        instance.data = rand() % 100;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int data) {
    printf("Strategy 1: Data doubled = %d\n", data * 2);
}

void strategy2(int data) {
    printf("Strategy 2: Data incremented = %d\n", data + 1);
}

void setStrategy(Strategy* strategy, void (*execute)(int)) {
    strategy->execute = execute;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy strategy;
    setStrategy(&strategy, strategy1);

    strategy.execute(singleton->data);

    setStrategy(&strategy, strategy2);

    strategy.execute(singleton->data);

    return 0;
}