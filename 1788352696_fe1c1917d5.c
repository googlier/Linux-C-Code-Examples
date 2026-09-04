#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void executeAdd(int num) {
    Singleton* singleton = getInstance();
    printf("Current value: %d\n", singleton->value + num);
}

void executeSubtract(int num) {
    Singleton* singleton = getInstance();
    printf("Current value: %d\n", singleton->value - num);
}

Strategy strategies[] = {executeAdd, executeSubtract};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    int num = rand() % 50;
    strategies[choice](num);
    return 0;
}