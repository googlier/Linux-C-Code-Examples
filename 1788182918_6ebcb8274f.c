#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy design pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void executeAdd(int x) {
    printf("Added: %d\n", x);
}

void executeSubtract(int x) {
    printf("Subtracted: %d\n", x);
}

Strategy strategies[] = { { executeAdd }, { executeSubtract } };

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    int operation = rand() % 2;
    strategies[operation].execute(singleton->value);

    return 0;
}