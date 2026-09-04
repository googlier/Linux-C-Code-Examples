#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

// Singleton struct
typedef struct {
    int data;
} Singleton;

// Global instance of Singleton
Singleton* instance = NULL;

// Function to get the instance of Singleton
Singleton* get_instance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        instance->data = rand() % 100; // Initialize data randomly
    }
    return instance;
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    Singleton* singleton = get_instance();
    printf("Singleton data: %d\n", singleton->data);

    // Clean up
    free(singleton);

    return 0;
}