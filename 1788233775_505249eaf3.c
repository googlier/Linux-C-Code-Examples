#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    void (*createInstance)();
} Factory;

void createInstance() {
    getInstance();
}

Factory factory = {createInstance};

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void execute() {
    int* value = getInstance();
    printf("Value: %d\n", *value);
}

Strategy strategy = {execute};

int main() {
    srand(time(NULL));
    factory.createInstance();
    strategy.execute();
    return 0;
}