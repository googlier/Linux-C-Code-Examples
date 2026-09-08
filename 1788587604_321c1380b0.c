#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % MAX_SIZE;
    return &instance;
}

void displayValue() {
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);
}

int main() {
    srand(time(0));
    displayValue();
    return 0;
}