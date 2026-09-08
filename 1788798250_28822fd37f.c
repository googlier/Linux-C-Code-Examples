#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100; // Random initialization
    }
    return instance;
}

int main() {
    srand(time(0)); // Seed for random number generation
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);
    return 0;
}