#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

int main() {
    srand(time(0));

    Singleton* instance = getInstance();
    instance->data = rand() % 100;

    printf("Random number: %d\n", instance->data);

    return 0;
}