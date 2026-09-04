#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

typedef struct {
    int value;
    int (*addValue)(int);
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
        instance->addValue = (int (*)(int))malloc(sizeof(int (*)(int)));
        *(instance->addValue) = (int (*)(int))addValue;
    }
    return instance;
}

int addValue(int x) {
    getInstance()->value += x;
    return getInstance()->value;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    printf("Random Value: %d\n", randomValue);

    getInstance()->addValue(randomValue);
    printf("New Value: %d\n", getInstance()->value);

    return 0;
}