#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static int *instance = NULL;

int *get_instance() {
    if (instance == NULL) {
        instance = (int *)malloc(sizeof(int));
        *instance = rand() % 100;  // Random value between 0 and 99
    }
    return instance;
}

int main() {
    srand(time(NULL));  // Seed for random number generation

    int *singleton = get_instance();
    printf("Singleton value: %d\n", *singleton);

    // Ensuring only one instance is created
    int *singleton2 = get_instance();
    printf("Singleton value (should be the same): %d\n", *singleton2);

    return 0;
}