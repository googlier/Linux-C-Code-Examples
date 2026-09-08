#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void executeAdd(int a) {
    Singleton *s = getInstance();
    s->value += a;
}

void executeSubtract(int a) {
    Singleton *s = getInstance();
    s->value -= a;
}

Strategy strategies[] = { {executeAdd}, {executeSubtract} };

int main() {
    srand(time(0));

    int operation = rand() % 2;
    int value = rand() % 50;

    strategies[operation].execute(value);

    Singleton *s = getInstance();
    printf("Value: %d\n", s->value);

    return 0;
}