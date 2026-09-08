#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton instance
static int* instance = NULL;

// Singleton creation function
int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = 42; // Some initial value
    }
    return instance;
}

// Free the instance
void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    // Create singleton instance
    int* singleton = getInstance();

    // Use the singleton instance
    printf("Singleton value: %d\n", *singleton);

    // Free the singleton instance
    freeInstance();

    return 0;
}