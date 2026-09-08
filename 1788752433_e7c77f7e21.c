#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.instance = &instance;
        instance.data = rand() % 100;
        initialized = 1;
    }

    return instance.instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int, int);
} Strategy;

void add(int a, int b) {
    printf("Add: %d + %d = %d\n", a, b, a + b);
}

void subtract(int a, int b) {
    printf("Subtract: %d - %d = %d\n", a, b, a - b);
}

void setStrategy(Strategy *strategy, int operation) {
    if (operation == 1) {
        strategy->execute = add;
    } else {
        strategy->execute = subtract;
    }
}

int main() {
    srand(time(0));

    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy strategy;
    setStrategy(&strategy, rand() % 2 + 1);
    strategy.execute(10, 5);

    return 0;
}