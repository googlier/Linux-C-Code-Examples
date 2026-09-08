#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation in C

// Singleton instance
static struct Singleton* instance = NULL;

// Singleton structure
struct Singleton {
    int data;
};

// Function to get the instance of Singleton
struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        instance->data = rand() % 100; // Initialize data with a random number
    }
    return instance;
}

// Function to display data
void displayData() {
    struct Singleton* singleton = getInstance();
    printf("Data: %d\n", singleton->data);
}

int main() {
    srand(time(0)); // Seed for random number generation
    displayData(); // Display data from the singleton instance
    return 0;
}