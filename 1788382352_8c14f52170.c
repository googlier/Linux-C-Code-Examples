#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int *single_instance = NULL;

int* get_single_instance() {
    if (single_instance == NULL) {
        single_instance = (int*) malloc(sizeof(int));
        *single_instance = rand() % 100; // Random number between 0 and 99
    }
    return single_instance;
}

int main() {
    srand(time(0)); // Seed for random number generation

    int *instance1 = get_single_instance();
    int *instance2 = get_single_instance();

    printf("Instance 1: %d\n", *instance1);
    printf("Instance 2: %d\n", *instance2);

    if (*instance1 == *instance2) {
        printf("Both instances are the same.\n");
    } else {
        printf("Instances are different.\n");
    }

    free(single_instance);

    return 0;
}