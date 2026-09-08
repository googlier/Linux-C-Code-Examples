#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100; // Random value between 0 and 99
    }
    return instance;
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    free(singleton); // Free the allocated memory
    return 0;
}