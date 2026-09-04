#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

void setStrategy(Strategy *strategy, int (*func)(int, int)) {
    strategy->execute = func;
}

int main() {
    srand(time(0));
    
    // Singleton usage
    Singleton *singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);
    
    // Strategy usage
    Strategy strategy;
    setStrategy(&strategy, add);
    printf("Result of addition: %d\n", strategy.execute(5, 3));
    
    setStrategy(&strategy, subtract);
    printf("Result of subtraction: %d\n", strategy.execute(10, 4));
    
    return 0;
}