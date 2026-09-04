#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void executeAdd(int value) {
    Singleton *instance = getInstance();
    instance->data += value;
    printf("Added %d, new value: %d\n", value, instance->data);
}

void executeSubtract(int value) {
    Singleton *instance = getInstance();
    instance->data -= value;
    printf("Subtracted %d, new value: %d\n", value, instance->data);
}

Strategy strategies[] = {
    {executeAdd},
    {executeSubtract}
};

int main() {
    srand(time(NULL));
    Strategy *strategy = strategies[rand() % 2];
    int value = rand() % 50;
    strategy->execute(value);
    return 0;
}