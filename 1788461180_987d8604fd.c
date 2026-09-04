#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Function to demonstrate usage of Singleton
void displayValue() {
    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);
}

int main() {
    srand(time(0));
    displayValue();
    displayValue();
    return 0;
}