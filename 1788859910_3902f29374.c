#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES] = {0};
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instance[count].data = rand() % 100;
        count++;
    }
    return instance;
}

// Strategy Design Pattern
typedef void (*Strategy)();

void strategyA() {
    Singleton* singleton = getInstance();
    printf("Strategy A: Singleton Data = %d\n", singleton->data);
}

void strategyB() {
    Singleton* singleton = getInstance();
    printf("Strategy B: Singleton Data = %d\n", singleton->data);
}

Strategy strategies[] = {strategyA, strategyB};

int main() {
    srand(time(0));
    int choice = rand() % 2;
    strategies[choice]();
    return 0;
}