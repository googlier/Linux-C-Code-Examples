#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100; // Random value between 0 and 99
    return &instance;
}

int main() {
    srand(time(0));
    Singleton* instance = getInstance();
    printf("Random Value: %d\n", instance->value);
    return 0;
}