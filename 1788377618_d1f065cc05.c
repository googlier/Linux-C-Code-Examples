#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void executeAdd(int a) {
    printf("Result: %d\n", a + 10);
}

void executeSubtract(int a) {
    printf("Result: %d\n", a - 5);
}

void executeMultiply(int a) {
    printf("Result: %d\n", a * 2);
}

Strategy strategies[] = {executeAdd, executeSubtract, executeMultiply};
int strategyIndex = rand() % 3;

int main() {
    srand(time(NULL));
    int data = rand() % 100;
    Singleton* singleton = getInstance(data);
    printf("Singleton data: %d\n", singleton->data);

    strategies[strategyIndex](data);

    return 0;
}