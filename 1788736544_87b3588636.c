#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;
    
    if (instanceCount < MAX_INSTANCES) {
        instanceCount++;
        instance.data = rand() % 100;
        return &instance;
    }
    return NULL;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int strategyA(int x) {
    return x * x;
}

int strategyB(int x) {
    return x + x;
}

void setStrategy(Strategy* s, int (*func)(int)) {
    s->execute = func;
}

int main() {
    srand(time(NULL));
    
    Singleton* singleton = getInstance();
    if (singleton != NULL) {
        printf("Singleton data: %d\n", singleton->data);
    } else {
        printf("Cannot create more instances\n");
    }
    
    Strategy strategy;
    setStrategy(&strategy, strategyA);
    printf("Strategy A result: %d\n", strategy.execute(5));
    
    setStrategy(&strategy, strategyB);
    printf("Strategy B result: %d\n", strategy.execute(5));
    
    return 0;
}