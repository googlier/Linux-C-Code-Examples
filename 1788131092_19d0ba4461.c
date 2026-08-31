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
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int*);

void strategyA(int* data) {
    *data = *data * 2;
}

void strategyB(int* data) {
    *data = *data + 10;
}

void context(Strategy strategy, int* data) {
    strategy(data);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int data = singleton->value;
    context(strategyA, &data);
    printf("After Strategy A: %d\n", data);

    context(strategyB, &data);
    printf("After Strategy B: %d\n", data);

    return 0;
}
```