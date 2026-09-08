#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

static Singleton* instance[MAX_INSTANCE] = {NULL};

Singleton* getInstance(int data) {
    if (instance[0] == NULL) {
        instance[0] = (Singleton*)malloc(sizeof(Singleton));
        instance[0]->data = data;
    }
    return instance[0];
}

void destroyInstance() {
    if (instance[0] != NULL) {
        free(instance[0]);
        instance[0] = NULL;
    }
}

// Problem: Implement a function to generate a random number between min and max (inclusive)

int generateRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

int main() {
    srand(time(0));

    // Create a singleton instance with random data
    int randomData = generateRandomNumber(1, 100);
    Singleton* singleton = getInstance(randomData);

    printf("Random number from singleton: %d\n", singleton->data);

    // Generate and print a new random number
    int newRandomNumber = generateRandomNumber(1, 100);
    printf("New random number: %d\n", newRandomNumber);

    // Destroy the singleton instance
    destroyInstance();

    return 0;
}