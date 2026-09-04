#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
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

// Factory design pattern
typedef struct {
    void (*create)();
} Factory;

void createRandomNumber() {
    printf("Random Number: %d\n", getInstance()->value);
}

Factory factory = {createRandomNumber};

// Command design pattern
typedef struct {
    void (*execute)();
} Command;

void executeFactory() {
    factory.create();
}

Command command = {executeFactory};

int main() {
    srand(time(NULL));
    command.execute();
    return 0;
}