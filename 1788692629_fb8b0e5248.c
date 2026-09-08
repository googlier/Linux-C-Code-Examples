#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int *instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = 0;
    }
    return instance;
}

// Factory Pattern
typedef struct {
    int (*create)();
} Factory;

Factory factory = {
    .create = getInstance
};

// Strategy Pattern
typedef struct {
    void (*execute)();
} Strategy;

void executeStrategy() {
    int *counter = factory.create();
    (*counter)++;
    printf("Counter: %d\n", *counter);
}

int main() {
    srand(time(0));
    for (int i = 0; i < 5; i++) {
        executeStrategy();
    }
    return 0;
}