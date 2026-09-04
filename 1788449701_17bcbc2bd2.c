#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

void displayValue() {
    Singleton* instance = getSingletonInstance();
    printf("Value: %d\n", instance->value);
}

int main() {
    srand(time(0));
    displayValue();
    return 0;
}