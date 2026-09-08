#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1
typedef struct {
    int data;
} Singleton;

static Singleton* instance = NULL;
static int instances = 0;

Singleton* getSingleton(int data) {
    if (instances < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instances++;
    }
    return instance;
}

void destroySingleton() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instances = 0;
    }
}

// Problem: Generate a list of random numbers and find the maximum using the Singleton pattern

int main() {
    srand(time(NULL));
    int n = 10; // Number of random numbers
    int* numbers = (int*)malloc(n * sizeof(int));

    // Generate random numbers and store in the list
    for (int i = 0; i < n; i++) {
        numbers[i] = rand() % 100;
    }

    // Find the maximum using the Singleton pattern
    Singleton* maxSingleton = getSingleton(numbers[0]);
    for (int i = 1; i < n; i++) {
        if (numbers[i] > maxSingleton->data) {
            maxSingleton->data = numbers[i];
        }
    }

    printf("The maximum number is: %d\n", maxSingleton->data);

    // Clean up
    destroySingleton();
    free(numbers);

    return 0;
}