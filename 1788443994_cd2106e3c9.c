#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton *getInstance(int val) {
    static Singleton *instance = NULL;
    static int instance_count = 0;
    if (instance_count < MAX_INSTANCE) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->value = val;
        instance_count++;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

void setStrategy(Strategy *s, int (*fn)(int, int)) {
    s->execute = fn;
}

// Main function
int main() {
    srand(time(0));
    int num1 = rand() % 100;
    int num2 = rand() % 100;
    int choice = rand() % 2;

    Strategy strategy;
    if (choice == 0) {
        setStrategy(&strategy, add);
    } else {
        setStrategy(&strategy, subtract);
    }

    Singleton *singleton = getInstance(num1);
    int result = strategy.execute(singleton->value, num2);

    printf("Result: %d\n", result);

    free(singleton);
    return 0;
}