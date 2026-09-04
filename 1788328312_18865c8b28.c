#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton structure
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

// Create or get Singleton instance
Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

// Function to demonstrate Singleton usage
void useSingleton(int value) {
    Singleton *singleton = getInstance(value);
    printf("Singleton data: %d\n", singleton->data);
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    useSingleton(randomValue);
    return 0;
}