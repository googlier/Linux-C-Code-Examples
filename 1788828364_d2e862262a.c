#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getSingleton() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100; // Random value between 0 and 99
    }
    return instance;
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Singleton* singleton = getSingleton();
    printf("Singleton Value: %d\n", singleton->value);
    return 0;
}