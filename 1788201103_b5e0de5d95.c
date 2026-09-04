#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

void displayValue() {
    Singleton* instance = getInstance();
    printf("Value: %d\n", instance->value);
}

int main() {
    srand(time(NULL));
    displayValue();
    return 0;
}