#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            return NULL; // Handle memory allocation failure
        }
        instance->data = rand() % 100; // Initialize with a random number
    }
    return instance;
}

// Strategy Pattern
typedef void (*Strategy)();

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

void strategyC() {
    printf("Executing Strategy C\n");
}

Strategy strategies[] = {strategyA, strategyB, strategyC};
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getInstance();
    if (singleton != NULL) {
        printf("Singleton data: %d\n", singleton->data);
    }

    int chosenStrategy = rand() % strategyCount;
    strategies[chosenStrategy]();

    return 0;
}