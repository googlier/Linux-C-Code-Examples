#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES];
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instances[instanceCount].value = rand() % 100;
        instances[instanceCount].count = 1;
        instanceCount++;
    }
    return instances;
}

// Strategy Pattern
typedef struct {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy strategies[] = {
    { .execute = add },
    { .execute = subtract }
};

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance();
    int a = rand() % 100;
    int b = rand() % 100;
    int choice = rand() % 2;

    int result = strategies[choice].execute(a, b);

    printf("Random Value: %d\n", instance->value);
    printf("Random Numbers: %d, %d\n", a, b);
    printf("Result of Strategy %d: %d\n", choice, result);

    return 0;
}