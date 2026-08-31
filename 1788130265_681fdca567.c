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
    instance.value = rand() % 100; // Random value for demonstration
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*operation)();
} Strategy;

void operationA() {
    printf("Operation A\n");
}

void operationB() {
    printf("Operation B\n");
}

Strategy* getStrategy(char type) {
    static Strategy strategies[2] = { { operationA }, { operationB } };
    return &strategies[type - 'A'];
}

int main() {
    srand(time(NULL));

    // Singleton Pattern
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Strategy Pattern
    char type = 'A' + rand() % 2; // Randomly select between 'A' and 'B'
    Strategy* strategy = getStrategy(type);
    strategy->operation();

    return 0;
}
```