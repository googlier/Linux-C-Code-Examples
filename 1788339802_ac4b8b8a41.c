#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100; // Random data for demonstration
    return &instance;
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    return 0;
}