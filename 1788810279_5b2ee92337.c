#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int count = 0;
    if (instance == NULL && count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance != NULL) {
            instance->value = rand() % 100;
            count++;
        }
    }
    return instance;
}

// Strategy Design Pattern
typedef void (*Operation)(int);

void add(int x) {
    Singleton* instance = getInstance();
    instance->value += x;
    printf("Added %d, new value: %d\n", x, instance->value);
}

void subtract(int x) {
    Singleton* instance = getInstance();
    instance->value -= x;
    printf("Subtracted %d, new value: %d\n", x, instance->value);
}

void multiply(int x) {
    Singleton* instance = getInstance();
    instance->value *= x;
    printf("Multiplied by %d, new value: %d\n", x, instance->value);
}

void divide(int x) {
    Singleton* instance = getInstance();
    if (x != 0) {
        instance->value /= x;
        printf("Divided by %d, new value: %d\n", x, instance->value);
    } else {
        printf("Cannot divide by zero\n");
    }
}

int main() {
    srand(time(NULL));
    Operation ops[] = {add, subtract, multiply, divide};
    int numOps = sizeof(ops) / sizeof(ops[0]);

    for (int i = 0; i < 10; i++) {
        int opIndex = rand() % numOps;
        int value = rand() % 10 + 1;
        ops[opIndex](value);
    }

    return 0;
}