#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        srand(time(NULL));
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void executeAdd(int x) {
    printf("Result: %d\n", getInstance()->value + x);
}

void executeSubtract(int x) {
    printf("Result: %d\n", getInstance()->value - x);
}

Strategy strategies[] = { { executeAdd }, { executeSubtract } };

int main() {
    Strategy* strategy = &strategies[rand() % 2];
    strategy->execute(10);
    return 0;
}