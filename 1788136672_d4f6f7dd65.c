```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void add(int a) {
    printf("Add: %d\n", a);
}

void subtract(int a) {
    printf("Subtract: %d\n", a);
}

void executeStrategy(Strategy* strategy, int a) {
    strategy->execute(a);
}

int main() {
    srand(time(0));

    // Create Singleton instance
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    // Create Strategy instance
    Strategy strategy;
    int operation = rand() % 2;
    if (operation == 0) {
        strategy.execute = add;
    } else {
        strategy.execute = subtract;
    }

    // Execute Strategy
    executeStrategy(&strategy, singleton->value);

    return 0;
}
```