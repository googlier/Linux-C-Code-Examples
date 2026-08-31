#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        srand(time(0));
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void executeAdd(int num) {
    printf("Add: %d\n", getInstance()->value + num);
}

void executeSubtract(int num) {
    printf("Subtract: %d\n", getInstance()->value - num);
}

Strategy strategies[] = {
    {executeAdd},
    {executeSubtract}
};

int main() {
    int choice = rand() % 2;
    strategies[choice].execute(10);
    return 0;
}