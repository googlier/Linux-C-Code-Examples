#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int *single_instance = NULL;

int* get_instance() {
    if (single_instance == NULL) {
        single_instance = (int*)malloc(sizeof(int));
        *single_instance = rand();
    }
    return single_instance;
}

// Problem: Generate a random number and ensure it is unique across multiple function calls

int main() {
    srand(time(NULL)); // Seed for random number generation

    int *instance1 = get_instance();
    printf("Instance 1: %d\n", *instance1);

    int *instance2 = get_instance();
    printf("Instance 2: %d\n", *instance2);

    if (*instance1 == *instance2) {
        printf("The instances are the same, ensuring uniqueness failed.\n");
    } else {
        printf("The instances are different, ensuring uniqueness succeeded.\n");
    }

    free(instance1);
    free(instance2);

    return 0;
}