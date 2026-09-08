#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES];
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instanceCount++;
        return instances;
    }
    return NULL;
}

// Function to generate random numbers
int getRandomNumber(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

// Main function
int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    if (singleton != NULL) {
        singleton->data = getRandomNumber(1, 100);
        printf("Random Number: %d\n", singleton->data);
    } else {
        printf("Error: Singleton instance limit reached\n");
    }
    return 0;
}