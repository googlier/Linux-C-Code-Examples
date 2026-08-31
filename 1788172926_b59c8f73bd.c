#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategy1(int data) {
    printf("Strategy 1: %d\n", data * 2);
}

void strategy2(int data) {
    printf("Strategy 2: %d\n", data + 10);
}

Strategy* getStrategy(int type) {
    if (type == 1) {
        static Strategy s1 = {strategy1};
        return &s1;
    } else if (type == 2) {
        static Strategy s2 = {strategy2};
        return &s2;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;
    Strategy* strategy = getStrategy(rand() % 2 + 1);
    Singleton* instance = getInstance();
    instance->data = data;
    printf("Data: %d\n", instance->data);
    strategy->execute(instance->data);
    return 0;
}