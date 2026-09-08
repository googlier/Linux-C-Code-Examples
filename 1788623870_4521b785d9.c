#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void executeAdd(int value) {
    Singleton* singleton = getInstance(value);
    printf("Add: %d\n", singleton->value);
}

void executeSubtract(int value) {
    Singleton* singleton = getInstance(value);
    printf("Subtract: %d\n", singleton->value);
}

Strategy strategies[] = {
    {executeAdd},
    {executeSubtract}
};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    strategies[choice].execute(rand() % 100);
    return 0;
}