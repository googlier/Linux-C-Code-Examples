#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton structure
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

// Function to create an instance of Singleton
Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100; // Initialize data with a random number
    }
    return instance;
}

// Function to get the data from the Singleton instance
int getData() {
    Singleton *instance = getInstance();
    return instance->data;
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    // Get data from Singleton instance
    int data = getData();
    printf("Data from Singleton: %d\n", data);

    return 0;
}