```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand();
        instance.instance = &instance;
        initialized = 1;
    }
    return instance.instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void add(int data) {
    printf("Adding: %d\n", data);
}

void subtract(int data) {
    printf("Subtracting: %d\n", data);
}

void executeStrategy(Strategy *strategy, int data) {
    strategy->execute(data);
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    // Strategy Pattern Usage
    Strategy strategy;
    if (rand() % 2 == 0) {
        strategy.execute = add;
    } else {
        strategy.execute = subtract;
    }
    executeStrategy(&strategy, singletonInstance->data);

    return 0;
}
```