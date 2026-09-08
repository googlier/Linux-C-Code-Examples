#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton Instance
static struct Singleton* instance = NULL;

// Singleton structure
struct Singleton {
    int value;
};

// Function to get the singleton instance
struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100; // Random value between 0 and 99
    }
    return instance;
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    struct Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    return 0;
}