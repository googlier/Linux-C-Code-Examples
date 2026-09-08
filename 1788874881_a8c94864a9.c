#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Strategy Pattern Implementation
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing Strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing Strategy B with data: %d\n", data);
}

Strategy strategies[2] = { {strategyA}, {strategyB} };

void runStrategy(int strategyIndex, int data) {
    strategies[strategyIndex].execute(data);
}

int main() {
    srand(time(0));

    struct Singleton* singleton = getInstance();
    int data = singleton->data;

    runStrategy(rand() % 2, data);

    freeInstance();

    return 0;
}