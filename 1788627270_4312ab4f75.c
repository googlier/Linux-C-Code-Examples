#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }

    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(void);
} Strategy;

void executeAdd(void) {
    printf("Executing Addition\n");
}

void executeSubtract(void) {
    printf("Executing Subtraction\n");
}

Strategy* getStrategy(char* type) {
    if (strcmp(type, "add") == 0) {
        static Strategy strategy = {executeAdd};
        return &strategy;
    } else if (strcmp(type, "subtract") == 0) {
        static Strategy strategy = {executeSubtract};
        return &strategy;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy* strategy = getStrategy("add");
    if (strategy != NULL) {
        strategy->execute();
    } else {
        printf("Invalid strategy\n");
    }

    return 0;
}